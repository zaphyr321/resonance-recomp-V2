// vkshim: mengganti libvulkan.so milik sistem untuk libnnsdk.so (game).
// Fungsi vk* diteruskan ke Vulkan loader yang memakai driver kustom (PanVK) lewat libadrenotools.
// Dibuat otomatis dari daftar impor libnnsdk.so (113 fungsi).
#define _GNU_SOURCE
#include <dlfcn.h>
#include <link.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <android/log.h>
#if defined(USE_ADRENOTOOLS_OPEN) || defined(USE_ADRENOTOOLS)
#include <adrenotools/driver.h>
#endif

#define N_SYMS 113
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "vkshim", __VA_ARGS__)

__attribute__((visibility("hidden"))) void *g_tbl[N_SYMS];

#define STUB(i, name) \
    __attribute__((naked, visibility("default"))) void name(void) { \
        __asm__ volatile("adrp x16, g_tbl + " #i "*8\n" \
                         "ldr  x16, [x16, :lo12:g_tbl + " #i "*8]\n" \
                         "br   x16\n"); \
    }

STUB(0, vkAcquireNextImageKHR)
STUB(1, vkAllocateCommandBuffers)
STUB(2, vkAllocateDescriptorSets)
STUB(3, vkAllocateMemory)
STUB(4, vkBeginCommandBuffer)
STUB(5, vkBindBufferMemory)
STUB(6, vkBindImageMemory)
STUB(7, vkCmdBeginQuery)
STUB(8, vkCmdBeginRenderPass)
STUB(9, vkCmdBindDescriptorSets)
STUB(10, vkCmdBindIndexBuffer)
STUB(11, vkCmdBindPipeline)
STUB(12, vkCmdBindVertexBuffers)
STUB(13, vkCmdBlitImage)
STUB(14, vkCmdClearAttachments)
STUB(15, vkCmdClearColorImage)
STUB(16, vkCmdClearDepthStencilImage)
STUB(17, vkCmdCopyBuffer)
STUB(18, vkCmdCopyBufferToImage)
STUB(19, vkCmdCopyImage)
STUB(20, vkCmdCopyImageToBuffer)
STUB(21, vkCmdCopyQueryPoolResults)
STUB(22, vkCmdDispatch)
STUB(23, vkCmdDispatchIndirect)
STUB(24, vkCmdDraw)
STUB(25, vkCmdDrawIndexed)
STUB(26, vkCmdDrawIndexedIndirect)
STUB(27, vkCmdDrawIndirect)
STUB(28, vkCmdEndQuery)
STUB(29, vkCmdEndRenderPass)
STUB(30, vkCmdFillBuffer)
STUB(31, vkCmdPipelineBarrier)
STUB(32, vkCmdPushConstants)
STUB(33, vkCmdResetQueryPool)
STUB(34, vkCmdResolveImage)
STUB(35, vkCmdSetBlendConstants)
STUB(36, vkCmdSetScissor)
STUB(37, vkCmdSetStencilCompareMask)
STUB(38, vkCmdSetStencilReference)
STUB(39, vkCmdSetStencilWriteMask)
STUB(40, vkCmdSetViewport)
STUB(41, vkCmdWriteTimestamp)
STUB(42, vkCreateAndroidSurfaceKHR)
STUB(43, vkCreateBuffer)
STUB(44, vkCreateBufferView)
STUB(45, vkCreateCommandPool)
STUB(46, vkCreateComputePipelines)
STUB(47, vkCreateDescriptorPool)
STUB(48, vkCreateDescriptorSetLayout)
STUB(49, vkCreateDevice)
STUB(50, vkCreateFence)
STUB(51, vkCreateFramebuffer)
STUB(52, vkCreateGraphicsPipelines)
STUB(53, vkCreateImage)
STUB(54, vkCreateImageView)
STUB(56, vkCreatePipelineCache)
STUB(57, vkCreatePipelineLayout)
STUB(58, vkCreateQueryPool)
STUB(59, vkCreateRenderPass)
STUB(60, vkCreateSampler)
STUB(61, vkCreateSemaphore)
STUB(62, vkCreateShaderModule)
STUB(63, vkCreateSwapchainKHR)
STUB(64, vkDestroyBuffer)
STUB(65, vkDestroyBufferView)
STUB(66, vkDestroyDescriptorPool)
STUB(67, vkDestroyDescriptorSetLayout)
STUB(68, vkDestroyFramebuffer)
STUB(69, vkDestroyImage)
STUB(70, vkDestroyImageView)
STUB(71, vkDestroyPipeline)
STUB(72, vkDestroyPipelineCache)
STUB(73, vkDestroyPipelineLayout)
STUB(74, vkDestroySampler)
STUB(75, vkDestroyShaderModule)
STUB(76, vkDestroySurfaceKHR)
STUB(77, vkDestroySwapchainKHR)
STUB(78, vkEndCommandBuffer)
STUB(79, vkEnumerateDeviceExtensionProperties)
STUB(80, vkEnumeratePhysicalDevices)
STUB(81, vkFreeMemory)
STUB(82, vkGetBufferMemoryRequirements)
STUB(83, vkGetDeviceProcAddr)
STUB(84, vkGetDeviceQueue)
STUB(85, vkGetFenceStatus)
STUB(86, vkGetImageMemoryRequirements)
STUB(87, vkGetPhysicalDeviceFeatures)
STUB(88, vkGetPhysicalDeviceFeatures2)
STUB(89, vkGetPhysicalDeviceFormatProperties)
STUB(90, vkGetPhysicalDeviceMemoryProperties)
STUB(91, vkGetPhysicalDeviceProperties)
STUB(92, vkGetPhysicalDeviceProperties2)
STUB(93, vkGetPhysicalDeviceQueueFamilyProperties)
STUB(94, vkGetPhysicalDeviceSurfaceCapabilitiesKHR)
STUB(95, vkGetPhysicalDeviceSurfaceFormatsKHR)
STUB(96, vkGetPipelineCacheData)
STUB(97, vkGetQueryPoolResults)
STUB(98, vkGetSwapchainImagesKHR)
STUB(99, vkInvalidateMappedMemoryRanges)
STUB(100, vkMapMemory)
STUB(101, vkMergePipelineCaches)
STUB(102, vkQueuePresentKHR)
STUB(103, vkQueueSubmit)
STUB(104, vkQueueWaitIdle)
STUB(105, vkResetCommandBuffer)
STUB(106, vkResetDescriptorPool)
STUB(107, vkResetFences)
STUB(108, vkUnmapMemory)
STUB(109, vkUpdateDescriptorSets)
STUB(110, vkWaitForFences)
STUB(111, vkCmdSetDepthBias)
STUB(112, vkCmdSetDepthBounds)

static const char *const k_names[N_SYMS] = {
    "vkAcquireNextImageKHR",
    "vkAllocateCommandBuffers",
    "vkAllocateDescriptorSets",
    "vkAllocateMemory",
    "vkBeginCommandBuffer",
    "vkBindBufferMemory",
    "vkBindImageMemory",
    "vkCmdBeginQuery",
    "vkCmdBeginRenderPass",
    "vkCmdBindDescriptorSets",
    "vkCmdBindIndexBuffer",
    "vkCmdBindPipeline",
    "vkCmdBindVertexBuffers",
    "vkCmdBlitImage",
    "vkCmdClearAttachments",
    "vkCmdClearColorImage",
    "vkCmdClearDepthStencilImage",
    "vkCmdCopyBuffer",
    "vkCmdCopyBufferToImage",
    "vkCmdCopyImage",
    "vkCmdCopyImageToBuffer",
    "vkCmdCopyQueryPoolResults",
    "vkCmdDispatch",
    "vkCmdDispatchIndirect",
    "vkCmdDraw",
    "vkCmdDrawIndexed",
    "vkCmdDrawIndexedIndirect",
    "vkCmdDrawIndirect",
    "vkCmdEndQuery",
    "vkCmdEndRenderPass",
    "vkCmdFillBuffer",
    "vkCmdPipelineBarrier",
    "vkCmdPushConstants",
    "vkCmdResetQueryPool",
    "vkCmdResolveImage",
    "vkCmdSetBlendConstants",
    "vkCmdSetScissor",
    "vkCmdSetStencilCompareMask",
    "vkCmdSetStencilReference",
    "vkCmdSetStencilWriteMask",
    "vkCmdSetViewport",
    "vkCmdWriteTimestamp",
    "vkCreateAndroidSurfaceKHR",
    "vkCreateBuffer",
    "vkCreateBufferView",
    "vkCreateCommandPool",
    "vkCreateComputePipelines",
    "vkCreateDescriptorPool",
    "vkCreateDescriptorSetLayout",
    "vkCreateDevice",
    "vkCreateFence",
    "vkCreateFramebuffer",
    "vkCreateGraphicsPipelines",
    "vkCreateImage",
    "vkCreateImageView",
    "vkCreateInstance",
    "vkCreatePipelineCache",
    "vkCreatePipelineLayout",
    "vkCreateQueryPool",
    "vkCreateRenderPass",
    "vkCreateSampler",
    "vkCreateSemaphore",
    "vkCreateShaderModule",
    "vkCreateSwapchainKHR",
    "vkDestroyBuffer",
    "vkDestroyBufferView",
    "vkDestroyDescriptorPool",
    "vkDestroyDescriptorSetLayout",
    "vkDestroyFramebuffer",
    "vkDestroyImage",
    "vkDestroyImageView",
    "vkDestroyPipeline",
    "vkDestroyPipelineCache",
    "vkDestroyPipelineLayout",
    "vkDestroySampler",
    "vkDestroyShaderModule",
    "vkDestroySurfaceKHR",
    "vkDestroySwapchainKHR",
    "vkEndCommandBuffer",
    "vkEnumerateDeviceExtensionProperties",
    "vkEnumeratePhysicalDevices",
    "vkFreeMemory",
    "vkGetBufferMemoryRequirements",
    "vkGetDeviceProcAddr",
    "vkGetDeviceQueue",
    "vkGetFenceStatus",
    "vkGetImageMemoryRequirements",
    "vkGetPhysicalDeviceFeatures",
    "vkGetPhysicalDeviceFeatures2",
    "vkGetPhysicalDeviceFormatProperties",
    "vkGetPhysicalDeviceMemoryProperties",
    "vkGetPhysicalDeviceProperties",
    "vkGetPhysicalDeviceProperties2",
    "vkGetPhysicalDeviceQueueFamilyProperties",
    "vkGetPhysicalDeviceSurfaceCapabilitiesKHR",
    "vkGetPhysicalDeviceSurfaceFormatsKHR",
    "vkGetPipelineCacheData",
    "vkGetQueryPoolResults",
    "vkGetSwapchainImagesKHR",
    "vkInvalidateMappedMemoryRanges",
    "vkMapMemory",
    "vkMergePipelineCaches",
    "vkQueuePresentKHR",
    "vkQueueSubmit",
    "vkQueueWaitIdle",
    "vkResetCommandBuffer",
    "vkResetDescriptorPool",
    "vkResetFences",
    "vkUnmapMemory",
    "vkUpdateDescriptorSets",
    "vkWaitForFences",
    "vkCmdSetDepthBias",
    "vkCmdSetDepthBounds"
};

static void missing(void) {
    LOGI("fungsi Vulkan tidak ditemukan");
    abort();
}

// vk_icdGetInstanceProcAddr dari driver kustom. Dengan instance NULL hanya fungsi global yang dikembalikan,
// jadi fungsi instance/device diisi ulang setelah vkCreateInstance berhasil (lihat vk_resolve_instance).
typedef void *(*icd_gipa_t)(void *, const char *);
static icd_gipa_t g_icd;

static void vk_resolve_instance(void *inst) {
    int n = 0;
    for (int i = 0; i < N_SYMS; i++) {
        if (g_tbl[i] != (void *)&missing) continue;
        void *p = g_icd(inst, k_names[i]);
        if (p) { g_tbl[i] = p; n++; }
    }
    LOGI("vkCreateInstance: %d fungsi di-resolve ulang lewat instance", n);
}

typedef int (*vkCreateInstance_t)(const void *, const void *, void **);
__attribute__((visibility("default"))) int vkCreateInstance(const void *ci, const void *alloc, void **out) {
    int r = ((vkCreateInstance_t)g_tbl[55])(ci, alloc, out);
    if (r == 0 && out && *out && g_icd) vk_resolve_instance(*out);
    return r;
}

#if 1
static int read_text(const char *path, char *buf, size_t n) {
    FILE *f = fopen(path, "r");
    if (!f) return 0;
    size_t r = fread(buf, 1, n - 1, f);
    fclose(f);
    buf[r] = 0;
    while (r && (buf[r - 1] == '\n' || buf[r - 1] == '\r' || buf[r - 1] == ' ')) buf[--r] = 0;
    return (int)r;
}

static int safe_name(const char *s) {
    return s[0] && s[0] != '.' && !strchr(s, '/') && !strchr(s, '\\');
}

// Driver dipilih lewat layar "Driver GPU" (files/gpu_driver/selected + <nama>/meta.json + library).
// Verifikasi (seperti check() di MH Rise): apakah object yang sudah termuat berasal dari path driver yang dipilih.
struct vk_loaded_check { const char *want; int found; };
static int vk_loaded_cb(struct dl_phdr_info *info, size_t size, void *data) {
    (void)size;
    struct vk_loaded_check *c = (struct vk_loaded_check *)data;
    if (info->dlpi_name && strcmp(info->dlpi_name, c->want) == 0) { c->found = 1; return 1; }
    return 0;
}
static int vk_driver_loaded_from(const char *path) {
    struct vk_loaded_check c = { path, 0 };
    dl_iterate_phdr(vk_loaded_cb, &c);
    return c.found;
}

static void *open_custom_driver(void) {
    Dl_info di;
    if (!dladdr((void *)&open_custom_driver, &di) || !di.dli_fname) return NULL;
    char libdir[512];
    snprintf(libdir, sizeof libdir, "%s", di.dli_fname);
    char *slash = strrchr(libdir, '/');
    if (!slash) return NULL;
    *slash = 0;

    char pkg[256] = {0};
    FILE *f = fopen("/proc/self/cmdline", "r");
    if (f) { fread(pkg, 1, sizeof pkg - 1, f); fclose(f); }
    if (!pkg[0]) return NULL;

    char root[600], path[900], sel[256];
    snprintf(root, sizeof root, "/data/data/%s/files/gpu_driver", pkg);
    snprintf(path, sizeof path, "%s/selected", root);
    if (!read_text(path, sel, sizeof sel) || !safe_name(sel)) {
        LOGI("tidak ada driver dipilih: driver sistem");
        return NULL;
    }
    char ddir[900], meta[8192], lib[256] = {0};
    snprintf(ddir, sizeof ddir, "%s/%s", root, sel);
    snprintf(path, sizeof path, "%s/meta.json", ddir);
    if (!read_text(path, meta, sizeof meta)) { LOGI("meta.json tidak terbaca: %s", path); return NULL; }
    char *k = strstr(meta, "\"libraryName\"");
    if (k) {
        k = strchr(k + 13, ':');
        if (k) k = strchr(k, '"');
        if (k) {
            k++;
            char *e = strchr(k, '"');
            if (e && (size_t)(e - k) < sizeof lib) { memcpy(lib, k, e - k); lib[e - k] = 0; }
        }
    }
    if (!safe_name(lib)) { LOGI("libraryName tidak valid"); return NULL; }
    snprintf(path, sizeof path, "%s/%s", ddir, lib);
    if (access(path, R_OK) != 0) { LOGI("library driver tidak ada: %s", path); return NULL; }

    char tmp[600], parent[600];
    snprintf(parent, sizeof parent, "/data/data/%s/cache", pkg);
    snprintf(tmp, sizeof tmp, "%s/adrenotools/", parent);
    mkdir(parent, 0700);
    mkdir(tmp, 0700);
    strncat(ddir, "/", sizeof ddir - strlen(ddir) - 1);

    char lib_path[1024];
    snprintf(lib_path, sizeof lib_path, "%s%s", ddir, lib);  // ddir ya termina en '/'
#if defined(USE_ADRENOTOOLS_OPEN) || defined(USE_ADRENOTOOLS)
    void *h = adrenotools_open_libvulkan(RTLD_NOW, ADRENOTOOLS_DRIVER_CUSTOM, tmp, libdir,
                                         ddir, lib, NULL, NULL);
    LOGI("driver '%s' (%s): adrenotools_open_libvulkan -> %p", sel, lib, h);
#else
    // Muat langsung library driver dengan path absolut (tanpa adrenotools, yang gagal dengan driver non-Adreno).
    void *h = dlopen(lib_path, RTLD_NOW | RTLD_LOCAL);
    LOGI("driver '%s': dlopen %s -> %p%s%s", sel, lib_path, h, h ? "" : " err=", h ? "" : dlerror());
    if (h) {
        if (vk_driver_loaded_from(lib_path)) {
            LOGI("driver '%s': verifikasi OK, library termuat dari folder driver", sel);
        } else {
            LOGI("driver '%s': verifikasi GAGAL, library tidak termuat dari folder driver; pakai driver sistem", sel);
            dlclose(h);
            h = NULL;
        }
    }
#endif
    return h;
}
#endif

// Saklar: buat file ini untuk MEMATIKAN driver kustom (hapus file = driver kustom hidup).
#define OFF_SWITCH "/sdcard/NieR/no_custom_driver"

__attribute__((constructor)) static void vkshim_init(void) {
    void *h = NULL;
    if (access(OFF_SWITCH, F_OK) == 0)
        LOGI("saklar OFF ditemukan (%s): driver kustom dimatikan", OFF_SWITCH);
    else
        h = open_custom_driver();
    if (!h) {
        LOGI("memakai libvulkan.so bawaan sistem");
        h = dlopen("libvulkan.so", RTLD_NOW | RTLD_LOCAL);
    }
    // Driver kustom lewat adrenotools mengembalikan handle libvulkan.so (pakai vkGetInstanceProcAddr),
    // sedangkan ICD langsung memakai vk_icdGetInstanceProcAddr.
    icd_gipa_t icd = h ? (icd_gipa_t)dlsym(h, "vk_icdGetInstanceProcAddr") : NULL;
    if (!icd && h) icd = (icd_gipa_t)dlsym(h, "vkGetInstanceProcAddr");
    g_icd = icd;
    LOGI("vkGetInstanceProcAddr / vk_icdGetInstanceProcAddr: %s", icd ? "ada" : "tidak ada");
    int unresolved = 0;
    for (int i = 0; i < N_SYMS; i++) {
        void *p = h ? dlsym(h, k_names[i]) : NULL;
        if (!p && icd) p = icd(NULL, k_names[i]);
        g_tbl[i] = p ? p : (void *)&missing;
        if (!p) unresolved++;
    }
    LOGI("tabel Vulkan: %d dari %d belum ada sebelum vkCreateInstance", unresolved, N_SYMS);
}
