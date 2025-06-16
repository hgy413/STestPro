package com.aimline.pro.client.core.wxUtils;

import android.content.Context;

import java.io.ByteArrayOutputStream;
import java.io.Closeable;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.nio.charset.Charset;
import java.nio.charset.StandardCharsets;
import java.util.Enumeration;
import java.util.zip.ZipEntry;
import java.util.zip.ZipFile;

public class FileUtils {
    private static final boolean DEBUG = false;
    private static final int FILE_BYTE_BUFFER = 4096;
    private static final String TAG = FileUtils.class.getSimpleName();

    public static int copy(InputStream source, OutputStream destination) throws IOException {
        byte[] buffer = new byte[4096];
        int bytesRead = 0;
        while (true) {
            int read = source.read(buffer);
            if (read == -1) {
                return bytesRead;
            }
            bytesRead += read;
            destination.write(buffer, 0, read);
        }
    }

    public static int copyAndClose(InputStream source, OutputStream destination) throws IOException {
        try {
            byte[] buffer = new byte[4096];
            int bytesRead = 0;
            while (true) {
                int read = source.read(buffer);
                if (read == -1) {
                    return bytesRead;
                }
                bytesRead += read;
                destination.write(buffer, 0, read);
            }
        } finally {
            closeQuietly(source);
            closeQuietly(destination);
        }
    }

    public static void closeQuietly(Closeable closeableObject) {
        if (closeableObject != null) {
            try {
                closeableObject.close();
            } catch (IOException ignored) {
            }
        }
    }

    public static void extractAsset(Context context, String assetFileName, File destinationFile) throws IOException {
        destinationFile.getParentFile().mkdirs();
        copyAndClose(context.getAssets().open(assetFileName), new FileOutputStream(destinationFile));
    }

    public static void extractFile(File sourceZipFile, String sourcePath, File destinationFolder) throws IOException {
        ZipFile zipFile = null;
        ZipFile zipFile2 = null;
        try {
            zipFile = new ZipFile(sourceZipFile);
        } catch (Throwable th) {
            throw th;
        }
        try {
            Enumeration<? extends ZipEntry> entries = zipFile.entries();
            String canonicalPath = destinationFolder.getCanonicalPath();
            while (entries.hasMoreElements()) {
                ZipEntry entry = entries.nextElement();
                if (entry.getName().startsWith(sourcePath) && !entry.isDirectory()) {
                    File outputFile = new File(destinationFolder, entry.getName());
                    if (!outputFile.getCanonicalPath().startsWith(canonicalPath)) {
                        throw new IOException("security path " + entry.getName());
                    }
                    outputFile.getParentFile().mkdirs();
                    copyAndClose(zipFile.getInputStream(entry), new FileOutputStream(outputFile));
                }
            }
            try {
                zipFile.close();
            } catch (IOException e) {
                e.printStackTrace();
            }
        } catch (Throwable th2) {
            zipFile2 = zipFile;
            if (zipFile2 != null) {
                try {
                    zipFile2.close();
                } catch (IOException e2) {
                    e2.printStackTrace();
                }
            }
            throw th2;
        }
    }

    public static boolean deleteQuietly(File targetFile) {
        File[] filesList;
        try {
            if (!targetFile.isFile() && (filesList = targetFile.listFiles()) != null) {
                for (File file : filesList) {
                    deleteQuietly(file);
                }
            }
            return targetFile.delete();
        } catch (Exception ignored) {
            return false;
        }
    }

    public static String readString(File targetFile) {
        return readString(targetFile, StandardCharsets.UTF_8);
    }

    public static String readString(File targetFile, Charset charset) {
        try {
            FileInputStream fileInputStream = new FileInputStream(targetFile);
            String resultString = readString(fileInputStream, charset);
            fileInputStream.close();
            return resultString;
        } catch (IOException e) {
            e.printStackTrace();
            return null;
        }
    }

    public static String readString(InputStream inputStream, Charset charset) {
        ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        try {
            copy(inputStream, byteArrayOutputStream);
            if (charset != null) {
                return new String(byteArrayOutputStream.toByteArray(), charset);
            }
            return byteArrayOutputStream.toString();
        } catch (Throwable unused) {
            return null;
        }
    }

    public static void writeString(File targetFile, String content) throws IOException {
        FileOutputStream fileOutputStream = null;
        try {
            targetFile.getParentFile().mkdirs();
            fileOutputStream = new FileOutputStream(targetFile);
            fileOutputStream.write(content.getBytes());
        } finally {
            closeQuietly(fileOutputStream);
        }
    }
}
