// shim/vkshim.c
#define _GNU_SOURCE
#include <dlfcn.h>
#include <link.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <android/log.h>

#define N_SYMS 113
#define SDCARD_DIR "/sdcard/NieR"
#define LOG_FILE SDCARD_DIR "/vkshim-log.txt"
#define OFF_SWITCH SDCARD_DIR "/no_custom_driver"

__attribute__((visibility("hidden"))) void *g_tbl[N_SYMS];

static void vkshim_log(const char *fmt, ...) {
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    __android_log_print(ANDROID_LOG_INFO, "vkshim", "%s", buf);
    FILE *f = fopen(LOG_FILE, "a");
    if (f) {
        fprintf(f, "%s\n", buf);
        fclose(f);
    }
}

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
    "vkAcquireNextImageKHR", "vkAllocateCommandBuffers", "vkAllocateDescriptorSets",
    "vkAllocateMemory", "vkBeginCommandBuffer", "vkBindBufferMemory",
    "vkBindImageMemory", "vkCmdBeginQuery", "vkCmdBeginRenderPass",
    "vkCmdBindDescriptorSets", "vkCmdBindIndexBuffer", "vkCmdBindPipeline",
    "vkCmdBindVertexBuffers", "vkCmdBlitImage", "vkCmdClearAttachments",
    "vkCmdClearColorImage", "vkCmdClearDepthStencilImage", "vkCmdCopyBuffer",
    "vkCmdCopyBufferToImage", "vkCmdCopyImage", "vkCmdCopyImageToBuffer",
    "vkCmdCopyQueryPoolResults", "vkCmdDispatch", "vkCmdDispatchIndirect",
    "vkCmdDraw", "vkCmdDrawIndexed", "vkCmdDrawIndexedIndirect",
    "vkCmdDrawIndirect", "vkCmdEndQuery", "vkCmdEndRenderPass",
    "vkCmdFillBuffer", "vkCmdPipelineBarrier", "vkCmdPushConstants",
    "vkCmdResetQueryPool", "vkCmdResolveImage", "vkCmdSetBlendConstants",
    "vkCmdSetScissor", "vkCmdSetStencilCompareMask", "vkCmdSetStencilReference",
    "vkCmdSetStencilWriteMask", "vkCmdSetViewport", "vkCmdWriteTimestamp",
    "vkCreateAndroidSurfaceKHR", "vkCreateBuffer", "vkCreateBufferView",
    "vkCreateCommandPool", "vkCreateComputePipelines", "vkCreateDescriptorPool",
    "vkCreateDescriptorSetLayout", "vkCreateDevice", "vkCreateFence",
    "vkCreateFramebuffer", "vkCreateGraphicsPipelines", "vkCreateImage",
    "vkCreateImageView", "vkCreateInstance", "vkCreatePipelineCache",
    "vkCreatePipelineLayout", "vkCreateQueryPool", "vkCreateRenderPass",
    "vkCreateSampler", "vkCreateSemaphore", "vkCreateShaderModule",
    "vkCreateSwapchainKHR", "vkDestroyBuffer", "vkDestroyBufferView",
    "vkDestroyDescriptorPool", "vkDestroyDescriptorSetLayout", "vkDestroyFramebuffer",
    "vkDestroyImage", "vkDestroyImageView", "vkDestroyPipeline",
    "vkDestroyPipelineCache", "vkDestroyPipelineLayout", "vkDestroySampler",
    "vkDestroyShaderModule", "vkDestroySurfaceKHR", "vkDestroySwapchainKHR",
    "vkEndCommandBuffer", "vkEnumerateDeviceExtensionProperties", "vkEnumeratePhysicalDevices",
    "vkFreeMemory", "vkGetBufferMemoryRequirements", "vkGetDeviceProcAddr",
    "vkGetDeviceQueue", "vkGetFenceStatus", "vkGetImageMemoryRequirements",
    "vkGetPhysicalDeviceFeatures", "vkGetPhysicalDeviceFeatures2", "vkGetPhysicalDeviceFormatProperties",
    "vkGetPhysicalDeviceMemoryProperties", "vkGetPhysicalDeviceProperties", "vkGetPhysicalDeviceProperties2",
    "vkGetPhysicalDeviceQueueFamilyProperties", "vkGetPhysicalDeviceSurfaceCapabilitiesKHR", "vkGetPhysicalDeviceSurfaceFormatsKHR",
    "vkGetPipelineCacheData", "vkGetQueryPoolResults", "vkGetSwapchainImagesKHR",
    "vkInvalidateMappedMemoryRanges", "vkMapMemory", "vkMergePipelineCaches",
    "vkQueuePresentKHR", "vkQueueSubmit", "vkQueueWaitIdle",
    "vkResetCommandBuffer", "vkResetDescriptorPool", "vkResetFences",
    "vkUnmapMemory", "vkUpdateDescriptorSets", "vkWaitForFences",
    "vkCmdSetDepthBias", "vkCmdSetDepthBounds"
};

static void missing(void) {
    vkshim_log("ERROR: fungsi Vulkan tidak ditemukan saat dipanggil");
    abort();
}

typedef void *(*icd_gipa_t)(void *, const char *);
static icd_gipa_t g_icd;

static void vk_resolve_instance(void *inst) {
    int n = 0;
    for (int i = 0; i < N_SYMS; i++) {
        if (g_tbl[i] != (void *)&missing) continue;
        void *p = g_icd(inst, k_names[i]);
        if (p) { g_tbl[i] = p; n++; }
    }
    vkshim_log("vkCreateInstance: %d fungsi di-resolve ulang lewat instance", n);
}

typedef int (*vkCreateInstance_t)(const void *, const void *, void **);
__attribute__((visibility("default"))) int vkCreateInstance(const void *ci, const void *alloc, void **out) {
    int r = ((vkCreateInstance_t)g_tbl[55])(ci, alloc, out);
    if (r == 0 && out && *out && g_icd) vk_resolve_instance(*out);
    return r;
}
static int read_text(const char *path, char *buf, size_t n) {
    FILE *f = fopen(path, "r");
    if (!f) return 0;
    size_t r = fread(buf, 1, n - 1, f);
    fclose(f);
    buf[r] = 0;
    while (r && (buf[r - 1] == '\n' || buf[r - 1] == '\r' || buf[r - 1] == ' ')) buf[--r] = 0;
    return (int)r;
}

static int copy_file(const char *src, const char *dst) {
    FILE *in = fopen(src, "rb");
    if (!in) return -1;
    FILE *out = fopen(dst, "wb");
    if (!out) { fclose(in); return -1; }
    static char buf[1 << 16];
    size_t n;
    int ok = 1;
    while ((n = fread(buf, 1, sizeof buf, in)) > 0)
        if (fwrite(buf, 1, n, out) != n) { ok = 0; break; }
    fclose(in);
    if (fclose(out) != 0) ok = 0;
    return ok ? 0 : -1;
}

static int safe_name(const char *s) {
    return s[0] && s[0] != '.' && !strchr(s, '/') && !strchr(s, '\\');
}

static void sync_from_sdcard(const char *root) {
    char sd_sel[512], app_sel[512], sel[256];
    snprintf(sd_sel, sizeof sd_sel, "%s/gpu_driver/selected", SDCARD_DIR);
    snprintf(app_sel, sizeof app_sel, "%s/selected", root);

    if (access(app_sel, R_OK) != 0 && read_text(sd_sel, sel, sizeof sel) && safe_name(sel)) {
        mkdir(root, 0700);
        copy_file(sd_sel, app_sel);
        char sd_dir[600], app_dir[600], sfile[700], dfile[700];
        snprintf(sd_dir, sizeof sd_dir, "%s/gpu_driver/%s", SDCARD_DIR, sel);
        snprintf(app_dir, sizeof app_dir, "%s/%s", root, sel);
        mkdir(app_dir, 0700);

        snprintf(sfile, sizeof sfile, "%s/meta.json", sd_dir);
        snprintf(dfile, sizeof dfile, "%s/meta.json", app_dir);
        if (access(sfile, R_OK) == 0) copy_file(sfile, dfile);

        snprintf(sfile, sizeof sfile, "%s/libvulkan_panfrost.so", sd_dir);
        snprintf(dfile, sizeof dfile, "%s/libvulkan_panfrost.so", app_dir);
        if (access(sfile, R_OK) == 0 && copy_file(sfile, dfile) == 0) {
            vkshim_log("auto-sync: menyalin %s -> %s", sfile, dfile);
        }
    }
}

static void *open_custom_driver(void) {
    char pkg[256] = {0};
    FILE *f = fopen("/proc/self/cmdline", "r");
    if (f) { fread(pkg, 1, sizeof pkg - 1, f); fclose(f); }
    if (!pkg[0]) return NULL;

    char root[600], path[900], sel[256];
    snprintf(root, sizeof root, "/data/data/%s/files/gpu_driver", pkg);
    sync_from_sdcard(root);

    snprintf(path, sizeof path, "%s/selected", root);
    if (!read_text(path, sel, sizeof sel) || !safe_name(sel)) {
        vkshim_log("tidak ada driver dipilih di %s: pakai driver sistem", path);
        return NULL;
    }

    char ddir[900], meta[8192], lib[256] = "libvulkan_panfrost.so";
    snprintf(ddir, sizeof ddir, "%s/%s", root, sel);
    snprintf(path, sizeof path, "%s/meta.json", ddir);
    if (read_text(path, meta, sizeof meta)) {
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
    }

    char lib_path[1024];
    snprintf(lib_path, sizeof lib_path, "%s/%s", ddir, lib);
    if (access(lib_path, R_OK) != 0) {
        vkshim_log("library driver tidak ditemukan: %s", lib_path);
        return NULL;
    }

    void *h = dlopen(lib_path, RTLD_NOW | RTLD_LOCAL);
    vkshim_log("driver '%s': dlopen %s -> %p%s%s", sel, lib_path, h, h ? "" : " err=", h ? "" : dlerror());
    return h;
}

__attribute__((constructor)) static void vkshim_init(void) {
    vkshim_log("---- vkshim init (PanVK direct dlopen) ----");
    void *h = NULL;
    if (access(OFF_SWITCH, F_OK) == 0)
        vkshim_log("saklar OFF ditemukan (%s): driver kustom dimatikan", OFF_SWITCH);
    else
        h = open_custom_driver();

    if (!h) {
        vkshim_log("memakai libvulkan.so bawaan sistem");
        h = dlopen("libvulkan.so", RTLD_NOW | RTLD_LOCAL);
    }

    icd_gipa_t icd = h ? (icd_gipa_t)dlsym(h, "vk_icdGetInstanceProcAddr") : NULL;
    if (!icd && h) icd = (icd_gipa_t)dlsym(h, "vkGetInstanceProcAddr");
    g_icd = icd;
    vkshim_log("GIPA entrypoint: %s", icd ? "ditemukan" : "TIDAK ADA");

    int unresolved = 0;
    for (int i = 0; i < N_SYMS; i++) {
        void *p = h ? dlsym(h, k_names[i]) : NULL;
        if (!p && icd) p = icd(NULL, k_names[i]);
        g_tbl[i] = p ? p : (void *)&missing;
        if (!p) unresolved++;
    }
    vkshim_log("tabel Vulkan: %d dari %d belum terisi sebelum vkCreateInstance", unresolved, N_SYMS);
}
