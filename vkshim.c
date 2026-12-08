/*
 * libvkshim.so: pengganti libvulkan.so untuk libnnsdk.so (tanpa libadrenotools).
 *
 * Alur:
 *  1. Saat dimuat (constructor), baca <data app>/files/gpu_driver/selected.
 *     Kalau ada driver kustom dan /sdcard/NieR/no_custom_driver tidak ada, salin
 *     libvulkan_panfrost.so dari /sdcard/NieR/gpu_driver/<nama>/ ke files/gpu_driver/<nama>/
 *     bila belum ada, lalu dlopen dari sana dan ambil vk_icdGetInstanceProcAddr.
 *  2. Kalau driver kustom gagal di tahap mana pun, pakai libvulkan.so sistem (vkGetInstanceProcAddr).
 *  3. Tidak pernah abort(): kegagalan dicatat ke logcat dan /sdcard/NieR/vkshim-log.txt,
 *     lalu fungsi yang tidak ada mengembalikan error.
 *
 * Semua vk* yang diimpor libnnsdk ada di vk_wrappers.inc (dibuat gen_vk_wrappers.py).
 */
#include <dirent.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <android/log.h>
#include <vulkan/vulkan.h>

#define VKSHIM_TAG "vkshim"
#define SDCARD_DIR "/sdcard/NieR"
#define LOG_FILE SDCARD_DIR "/vkshim-log.txt"
#define DRIVER_LIB "libvulkan_panfrost.so"

typedef PFN_vkVoidFunction (*gipa_fn)(VkInstance, const char*);
typedef PFN_vkVoidFunction (*gdpa_fn)(VkDevice, const char*);

static gipa_fn g_gipa;          /* vk_icdGetInstanceProcAddr del driver, o vkGetInstanceProcAddr del sistema */
static gdpa_fn g_gdpa;          /* vkGetDeviceProcAddr obtenido con vkGetInstanceProcAddr(instance, ...) */
static VkInstance g_instance;
static VkDevice g_device;
static int g_missing_logged;    /* límite de líneas de "no encontrada" para no llenar el log */
static char g_source[64] = "sistema";

static void vkshim_log(const char* fmt, ...) {
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    __android_log_print(ANDROID_LOG_INFO, VKSHIM_TAG, "%s", buf);
    FILE* f = fopen(LOG_FILE, "a");
    if (f) {
        fprintf(f, "%s\n", buf);
        fclose(f);
    }
}

static int file_exists(const char* p) { return access(p, F_OK) == 0; }

static void mkdir_quiet(const char* p) {
    mkdir(p, 0700);  /* EEXIST no es error */
}

/* Lee un fichero de texto y quita \r \n del final. Devuelve 0 si no bisa. */
static int read_line(const char* path, char* out, size_t cap) {
    FILE* f = fopen(path, "r");
    if (!f) return 0;
    size_t n = fread(out, 1, cap - 1, f);
    fclose(f);
    out[n] = 0;
    while (n > 0 && (out[n - 1] == '\n' || out[n - 1] == '\r' || out[n - 1] == ' ')) out[--n] = 0;
    return n > 0;
}

/* Salin fichero sumber→tujuan. Mengembalikan 0 jika berhasil. */
static int copy_file(const char* src, const char* dst) {
    FILE* in = fopen(src, "rb");
    if (!in) return -1;
    FILE* out = fopen(dst, "wb");
    if (!out) {
        fclose(in);
        return -1;
    }
    static char buf[1 << 16];
    size_t n;
    int ok = 1;
    while ((n = fread(buf, 1, sizeof buf, in)) > 0)
        if (fwrite(buf, 1, n, out) != n) { ok = 0; break; }
    fclose(in);
    if (fclose(out) != 0) ok = 0;
    return ok ? 0 : -1;
}

/* Nama paket = isi /proc/self/cmdline (untuk proses utama aplikasi, nama paketnya). */
static int package_name(char* out, size_t cap) {
    FILE* f = fopen("/proc/self/cmdline", "r");
    if (!f) return 0;
    size_t n = fread(out, 1, cap - 1, f);
    fclose(f);
    out[n] = 0;
    return n > 0;
}

static int load_custom_driver(void) {
    if (file_exists(SDCARD_DIR "/no_custom_driver")) {
        vkshim_log("vkshim: no_custom_driver ada, pakai driver sistem");
        return 0;
    }
    char pkg[128];
    if (!package_name(pkg, sizeof pkg)) {
        vkshim_log("vkshim: tidak bisa membaca nama paket");
        return 0;
    }
    char base[320], sel[128];
    snprintf(base, sizeof base, "/data/data/%s/files/gpu_driver", pkg);
    char sel_path[400];
    snprintf(sel_path, sizeof sel_path, "%s/selected", base);
    if (!read_line(sel_path, sel, sizeof sel)) {
        vkshim_log("vkshim: %s tidak ada atau kosong, pakai driver sistem", sel_path);
        return 0;
    }

    char dir[480], dst[560], src[400], src_dir[400];
    snprintf(dir, sizeof dir, "%s/%s", base, sel);
    mkdir_quiet(base);
    mkdir_quiet(dir);
    snprintf(dst, sizeof dst, "%s/" DRIVER_LIB, dir);

    /* Salin dari folder sumber di /sdcard hanya kalau belum ada atau ukurannya beda. */
    snprintf(src_dir, sizeof src_dir, "%s/gpu_driver/%s", SDCARD_DIR, sel);
    snprintf(src, sizeof src, "%s/" DRIVER_LIB, src_dir);
    if (file_exists(src)) {
        struct stat a, b;
        int need = stat(dst, &b) != 0 || stat(src, &a) != 0 || a.st_size != b.st_size;
        if (need) {
            if (copy_file(src, dst) == 0)
                vkshim_log("vkshim: disalin %s -> %s", src, dst);
            else
                vkshim_log("vkshim: gagal menyalin %s (sudah ada di %s?)", src, dst);
        }
        char srcmeta[420], dstmeta[480];
        snprintf(srcmeta, sizeof srcmeta, "%s/meta.json", src_dir);
        snprintf(dstmeta, sizeof dstmeta, "%s/meta.json", dir);
        if (file_exists(srcmeta)) copy_file(srcmeta, dstmeta);
    }

    if (!file_exists(dst)) {
        vkshim_log("vkshim: %s tidak ada, baik di %s maupun %s", DRIVER_LIB, dst, src_dir);
        return 0;
    }
    void* h = dlopen(dst, RTLD_NOW | RTLD_LOCAL);
    if (!h) {
        vkshim_log("vkshim: dlopen %s gagal: %s", dst, dlerror());
        return 0;
    }
    gipa_fn f = (gipa_fn)dlsym(h, "vk_icdGetInstanceProcAddr");
    if (!f) {
        vkshim_log("vkshim: vk_icdGetInstanceProcAddr tidak ada di %s: %s", dst, dlerror());
        dlclose(h);
        return 0;
    }
    g_gipa = f;
    snprintf(g_source, sizeof g_source, "driver kustom %s", sel);
    vkshim_log("vkshim: driver kustom dimuat dari %s", dst);
    return 1;
}

static void load_system_driver(void) {
    void* h = dlopen("libvulkan.so", RTLD_NOW | RTLD_LOCAL);
    if (!h) {
        vkshim_log("vkshim: libvulkan.so sistem gagal dibuka: %s", dlerror());
        return;
    }
    g_gipa = (gipa_fn)dlsym(h, "vkGetInstanceProcAddr");
    if (!g_gipa) vkshim_log("vkshim: vkGetInstanceProcAddr sistem tidak ditemukan");
    snprintf(g_source, sizeof g_source, "sistem");
}

__attribute__((constructor)) static void vkshim_init(void) {
    vkshim_log("---- vkshim mulai ----");
    if (!load_custom_driver()) load_system_driver();
    vkshim_log("vkshim: sumber driver: %s, gipa %s", g_source, g_gipa ? "ada" : "TIDAK ADA");
}

/* kind: 0 = global (NULL), 1 = instance, 2 = device. Dipakai oleh wrapper di vk_wrappers.inc. */
static void* vkshim_resolve(int kind, const char* name) {
    void* f = NULL;
    if (!g_gipa) return NULL;
    if (kind == 0)
        f = (void*)g_gipa(NULL, name);
    else if (kind == 1 && g_instance)
        f = (void*)g_gipa(g_instance, name);
    else if (kind == 2 && g_gdpa && g_device)
        f = (void*)g_gdpa(g_device, name);
    if (!f && g_missing_logged < 200) {
        g_missing_logged++;
        vkshim_log("vkshim: fungsi '%s' (kind %d) tidak tersedia", name, kind);
    }
    return f;
}

static void vkshim_on_instance(VkInstance inst) {
    g_instance = inst;
    if (g_gipa) g_gdpa = (gdpa_fn)g_gipa(inst, "vkGetDeviceProcAddr");
}

static void vkshim_on_device(VkDevice dev) { g_device = dev; }

/* Dua fungsi ini ditulis tangan karena bentuknya khusus (bukan dispatch biasa). */
VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vkGetInstanceProcAddr(VkInstance instance, const char* pName) {
    if (!g_gipa) return NULL;
    return g_gipa(instance, pName);
}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vkGetDeviceProcAddr(VkDevice device, const char* pName) {
    if (!g_gdpa) return NULL;
    return g_gdpa(device, pName);
}

#include "vk_wrappers.inc"
