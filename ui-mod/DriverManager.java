package io.github.iamwilmar.resonanceport;

import android.content.Context;
import android.net.Uri;
import java.io.*;
import java.util.*;
import java.util.zip.*;

public class DriverManager {
    public static File getDriverRoot(Context ctx) {
        File dir = new File(ctx.getFilesDir(), "gpu_driver");
        if (!dir.exists()) dir.mkdirs();
        return dir;
    }

    public static String getSelected(Context ctx) {
        File f = new File(getDriverRoot(ctx), "selected");
        if (!f.exists()) return "system";
        try (BufferedReader br = new BufferedReader(new FileReader(f))) {
            String s = br.readLine();
            return (s != null && !s.trim().isEmpty()) ? s.trim() : "system";
        } catch (Exception e) {
            return "system";
        }
    }

    public static void setSelected(Context ctx, String name) {
        File root = getDriverRoot(ctx);
        File sel = new File(root, "selected");
        File off = new File("/sdcard/NieR/no_custom_driver");
        try {
            if ("system".equals(name)) {
                if (sel.exists()) sel.delete();
                off.getParentFile().mkdirs();
                new FileOutputStream(off).close();
            } else {
                if (off.exists()) off.delete();
                try (FileOutputStream fos = new FileOutputStream(sel)) {
                    fos.write(name.getBytes("UTF-8"));
                }
            }
        } catch (Exception ignored) {}
    }

    public static List<String> listDrivers(Context ctx) {
        List<String> list = new ArrayList<>();
        File[] files = getDriverRoot(ctx).listFiles();
        if (files != null) {
            for (File f : files) {
                if (f.isDirectory()) list.add(f.getName());
            }
        }
        Collections.sort(list);
        return list;
    }

    public static String importZip(Context ctx, Uri uri, String fallbackName) throws Exception {
        String folderName = fallbackName.replaceAll("[^a-zA-Z0-9._-]", "_");
        if (folderName.endsWith(".zip")) folderName = folderName.substring(0, folderName.length() - 4);
        if (folderName.isEmpty()) folderName = "panvk_" + System.currentTimeMillis();

        File destDir = new File(getDriverRoot(ctx), folderName);
        if (!destDir.exists()) destDir.mkdirs();

        String foundSo = null;
        boolean hasMeta = false;

        try (InputStream is = ctx.getContentResolver().openInputStream(uri);
             ZipInputStream zis = new ZipInputStream(new BufferedInputStream(is))) {
            ZipEntry ze;
            byte[] buf = new byte[16384];
            while ((ze = zis.getNextEntry()) != null) {
                if (ze.isDirectory()) continue;
                String base = new File(ze.getName()).getName();
                if (base.endsWith(".so") || base.equals("meta.json")) {
                    File out = new File(destDir, base);
                    try (FileOutputStream fos = new FileOutputStream(out)) {
                        int n;
                        while ((n = zis.read(buf)) > 0) fos.write(buf, 0, n);
                    }
                    if (base.endsWith(".so")) foundSo = base;
                    if (base.equals("meta.json")) hasMeta = true;
                }
            }
        }

        if (foundSo == null) throw new Exception("File .so driver tidak ditemukan di dalam ZIP");
        if (!hasMeta) {
            String meta = "{\"schemaVersion\":1,\"name\":\"" + folderName + "\",\"libraryName\":\"" + foundSo + "\"}";
            try (FileOutputStream fos = new FileOutputStream(new File(destDir, "meta.json"))) {
                fos.write(meta.getBytes("UTF-8"));
            }
        }
        setSelected(ctx, folderName);
        return folderName;
    }
}
