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
//            if (packageName.equals(ProNEngine.abc("892E1F60E76385EFB9DD31D9741B0092807C98A55C483410E9820BCC294511BF"))) {// "com.miniclip.eightballpool"
//                int verCode = PCore.get().getUnHookPackageManager_old().getPackageInfo(ProNEngine.abc("892E1F60E76385EFB9DD31D9741B0092807C98A55C483410E9820BCC294511BF"), 0).versionCode;
//                patchData = PCore.get().getContext()
//                        .getSharedPreferences("BCDEFGHI", Context.MODE_MULTI_PROCESS)
//                        .getString("" + verCode + "-p", "");
//            }
            String strGamesPkg = "com.google.android.play.games";
            int verCode = PCore.get().getUnHookPackageManager_old().getPackageInfo("com.miniclip.carrom", 0).versionCode;
            boolean isMainApp = PCore.get().getContext().getSharedPreferences("BCDEFGHI", Context.MODE_MULTI_PROCESS).getBoolean("" + verCode + "-ima", false);
            boolean isHideAll = PCore.get().getContext().getSharedPreferences("BCDEFGHI", Context.MODE_MULTI_PROCESS).getBoolean("" + verCode + "-iha", false);
            boolean isLocalFragment = PCore.get().getContext().getSharedPreferences("BCDEFGHI", Context.MODE_MULTI_PROCESS).getBoolean("" + verCode + "-ilf", false);
            String pluginNativeLibraryDir = "";
            try {
                pluginNativeLibraryDir = PCore.get().getHostApplicationInfo().nativeLibraryDir;
            } catch (Throwable e) {
                //
            }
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
    private static native void nativeGetMethod2(Method mthA, Method mthB); // replaceMethod
    private static native void nativeGetDeclaredMethod2(Object method); // nativeHookConstructorNewInstance

    // emu
    public static native boolean detect();
    public static native String native_get(String key);

    // AES解密
    public static native String nativeMark1(String str); // 解密Code
    public static native String nativeMark2(String str); // 加密FCode

    public static native String abc(String str);
    // AES加密
    // public static native String cba(String str);

    // json字符串解密,注意发布时屏蔽
    // public static native String efg(String str);
    // json字符串加密
    // public static native String gfe(String str);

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
