package com.aimline.pro.helper.compat;

import android.annotation.TargetApi;
import android.os.Build;

import com.aimline.pro.helper.utils.VLog;

import java.io.File;
import java.util.Collections;
import java.util.Enumeration;
import java.util.HashSet;
import java.util.Set;
import java.util.zip.ZipEntry;
import java.util.zip.ZipFile;

import mirror.com.android.internal.content.NativeLibraryHelper;

public class NativeLibraryHelperCompat {

    private static String TAG = NativeLibraryHelperCompat.class.getSimpleName();
    private Object handle;

    public NativeLibraryHelperCompat(File packageFile) {
        try {
            this.handle = NativeLibraryHelper.Handle.create.callWithException(packageFile);
        } catch (Throwable e) {
            VLog.e(TAG, "failed to create NativeLibraryHelper handle.");
            e.printStackTrace();
        }
    }

    public int copyNativeBinaries(File sharedLibraryDir, String abi) {
        try {
            return NativeLibraryHelper.copyNativeBinaries.callWithException(handle, sharedLibraryDir, abi);
        } catch (Throwable e) {
            VLog.e(TAG, "failed to copyNativeBinaries.");
            e.printStackTrace();
        }
        return -1;
    }


    @TargetApi(Build.VERSION_CODES.LOLLIPOP)
    public static boolean is64bitAbi(String abi) {
        return "arm64-v8a".equals(abi)
                || "x86_64".equals(abi)
                || "mips64".equals(abi);
    }

    public static boolean is32bitAbi(String abi) {
        return "armeabi".equals(abi)
                || "armeabi-v7a".equals(abi)
                || "mips".equals(abi)
                || "x86".equals(abi);
    }

    public static boolean isHandledAbi(String abi) {
        return is32bitAbi(abi) || is64bitAbi(abi);
    }

    public static String findSupportedAbi(String[] supportAbis, Set<String> abis) {
        for (String supportAbi : supportAbis) {
            if (abis.contains(supportAbi)) {
                return supportAbi;
            }
        }
        return null;
    }

    @TargetApi(Build.VERSION_CODES.LOLLIPOP)
    public static boolean contain64bitAbi(Set<String> supportedAbis) {
        for (String supportedAbi : supportedAbis) {
            if (is64bitAbi(supportedAbi)) {
                return true;
            }
        }
        return false;
    }

    public static boolean contain32bitAbi(Set<String> abiList) {
        for (String supportedAbi : abiList) {
            if (is32bitAbi(supportedAbi)) {
                return true;
            }
        }
        return false;
    }


    public static Set<String> getPackageAbiList(String apk) {
        try {
            ZipFile apkFile = new ZipFile(apk);
            Enumeration<? extends ZipEntry> entries = apkFile.entries();
            Set<String> supportedABIs = new HashSet<String>();
            while (entries.hasMoreElements()) {
                ZipEntry entry = entries.nextElement();
                String name = entry.getName();
                if (name.contains("../")) {
                    continue;
                }
                if (name.startsWith("lib/") && !entry.isDirectory() && name.endsWith(".so")) {
                    String supportedAbi = name.substring(name.indexOf("/") + 1, name.lastIndexOf("/"));
                    supportedABIs.add(supportedAbi);
                }
            }
            return supportedABIs;
        } catch (Exception e) {
            e.printStackTrace();
        }
        return Collections.emptySet();
    }
}
