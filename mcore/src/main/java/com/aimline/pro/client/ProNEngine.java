package com.aimline.pro.client;

import android.content.Context;
import android.content.pm.ApplicationInfo;
import android.content.pm.PackageInfo;
import android.content.pm.PackageManager;
import android.os.Build;

import com.aimline.pro.client.core.PCore;
import com.aimline.pro.client.env.VirtualRuntime;
import com.aimline.pro.client.natives.NativeMethods;
import com.aimline.pro.helper.compat.BuildCompat;
import com.aimline.pro.helper.utils.VLog;

import com.aimline.pro.client.hiddenapibypass.HiddenApiBypass;

import java.lang.reflect.Field;
import java.lang.reflect.Member;
import java.lang.reflect.Method;

public class ProNEngine {

    private static final String TAG = ProNEngine.class.getSimpleName();
    private static boolean sFlag = false;

    static {
        try {
            if (VirtualRuntime.is64bit()) {
                System.loadLibrary(PCore.getConfig().getLibName(true)); // my
            } else {
                System.loadLibrary(PCore.getConfig().getLibName(false));
            }
            // System.loadLibrary(VirtualRuntime.adjustLibName());
        } catch (Throwable e) {
            VLog.e(TAG, VLog.getStackTraceString(e));
        }
    }

    public static void bypassHiddenAPIEnforcementPolicyIfNeeded() {
        if (BuildCompat.isR()) {
            HiddenApiBypass.setHiddenApiExemptions("L");
        } else if (BuildCompat.isPie()) {
            try {
                Method forNameMethod = Class.class.getDeclaredMethod("forName", String.class);
                Class<?> clazz = (Class<?>) forNameMethod.invoke(null, "dalvik.system.VMRuntime");
                Method getMethodMethod = Class.class.getDeclaredMethod("getDeclaredMethod", String.class, Class[].class);
                Method getRuntime = (Method) getMethodMethod.invoke(clazz, "getRuntime", new Class[0]);
                Method setHiddenApiExemptions = (Method) getMethodMethod.invoke(clazz, "setHiddenApiExemptions", new Class[]{String[].class});
                Object runtime = getRuntime.invoke(null);
                setHiddenApiExemptions.invoke(runtime, new Object[]{
                        new String[]{
                                "L"
                        }
                });
            } catch (Throwable e) {
                e.printStackTrace();
            }
        }
    }

    public static String getApkPath(Context context, String pkgName) {
        try {
            PackageManager pm = context.getPackageManager();
            PackageInfo pkgInfo = pm.getPackageInfo(pkgName, 0);
            ApplicationInfo ai = pkgInfo.applicationInfo;
            String path = ai.publicSourceDir != null ? ai.publicSourceDir : ai.sourceDir;
            return path;
        } catch (Throwable e) {
            return "";
        }
    }

    public static void launchEngine(String packageName) {
        if (sFlag) {
            return;
        }
        Object[] methods = {NativeMethods.gNativeMask, NativeMethods.gNativeLoad};
        try {
            String hostApkPath = getApkPath(PCore.get().getContext(), PCore.get().getHostPkg());
            String patchData = "";
            String strGamesPkg = "com.google.android.play.games";
            int verCode = PCore.get().getUnHookPackageManager_old().getPackageInfo("com.miniclip.soccerstars", 0).versionCode;
            boolean isMainApp = true;
            boolean isHideAll = false;
            boolean isLocalFragment = false;
            String pluginNativeLibraryDir = "";
            try {
                pluginNativeLibraryDir = PCore.get().getHostApplicationInfo().nativeLibraryDir;
            } catch (Throwable e) {
                //
            }
            VLog.e(TAG, "nativeLaunchEngine params: hostApkPath=" + hostApkPath + ", methods=" + methods
                                + ", context=" + PCore.get().getContext() + ", hostPkg=" + PCore.get().getHostPkg()
                                + ", packageName=" + packageName + ", isGmsInstalled=" + PCore.get().isAppInstalled(strGamesPkg)
                                + ", isArt=" + VirtualRuntime.isArt() + ", isMainApp=" + isMainApp
                                + ", isHideAll=" + isHideAll + ", isLocalFragment=" + isLocalFragment
                                + ", apiLevel=" + (BuildCompat.isR() ? 30 : Build.VERSION.SDK_INT)
                                + ", pluginNativeLibraryDir=" + pluginNativeLibraryDir
                                + ", patchData=" + patchData + ", gameVersion=" + verCode);
            nativeLaunchEngine(hostApkPath, methods, PCore.get().getContext(),PCore.get().getHostPkg(), packageName, PCore.get().isAppInstalled(strGamesPkg), VirtualRuntime.isArt(),
                    isMainApp, isHideAll, isLocalFragment, BuildCompat.isR() ? 30 : Build.VERSION.SDK_INT,
                    pluginNativeLibraryDir, patchData, verCode);
        } catch (Throwable e) {
            VLog.e(TAG, VLog.getStackTraceString(e));
        }
        sFlag = true;
    }

    private static Field getField(Class topClass, String fieldName) throws NoSuchFieldException {
        while (topClass != null && topClass != Object.class) {
            try {
                Field field = topClass.getDeclaredField(fieldName);
                field.setAccessible(true);
                return field;
            } catch (Exception e) {
            }
            topClass = topClass.getSuperclass();
        }
        throw new NoSuchFieldException(fieldName);
    }

    public static Field artMethodField;

    public static long getArtMethod(Member member) {
        if (artMethodField == null) {
            try {
                artMethodField = getField(Method.class, "artMethod");
            } catch (NoSuchFieldException e) {
            }
        }
        if (artMethodField == null)
            return 0;
        try {
            return (long) artMethodField.get(member);
        } catch (IllegalAccessException e) {
            return 0;
        }
    }

    private static native void nativeLaunchEngine(String hostPath, Object[] method, Context context, String hostPackageName, String appPackageName, boolean isGmsInstalled,
                                                  boolean isArt, boolean isMainApp, boolean isHideAll, boolean isLocalFragment, int apiLevel, String pluginNativeLibraryDir, String patchData, int gameVersion);
    private static native void nativeMark();

    private static native Method nativeGetDeclaredMethod(Object object, String name, Class<?>[] parameterTypes);
    private static native Method nativeGetMethod(Object object, String name, Class<?>[] parameterTypes);
    private static native Field nativeGetDeclaredField(Object object, String name);

    public static Field getDeclaredField(Class<?> obj, String name) {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.Q) {
            return nativeGetDeclaredField(obj, name);
        } else {
            try {
                Method getDeclaredField = Class.class.getMethod("getDeclaredField", String.class);
                return (Field) getDeclaredField.invoke(obj, name);
            } catch (Throwable ignored) {
                return null;
            }
        }
    }
}
