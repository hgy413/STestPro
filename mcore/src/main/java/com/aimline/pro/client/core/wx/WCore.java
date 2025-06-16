package com.aimline.pro.client.core.wx;

import android.annotation.SuppressLint;
import android.app.Application;
import android.content.Context;
import android.content.Intent;
import android.content.pm.ApplicationInfo;
import android.content.pm.PackageInfo;
import android.content.pm.PackageManager;
import android.os.Process;
import android.text.TextUtils;

import com.aimline.pro.client.PClient;
import com.aimline.pro.client.core.AppCallback;
import com.aimline.pro.client.core.PCore;
import com.aimline.pro.helper.utils.ProcessUtils;
import com.aimline.pro.helper.utils.VLog;
import com.aimline.pro.client.core.wx.sdk.HackApi;
import com.aimline.pro.client.core.wx.sdk.HackRuntime;

import java.util.List;
import java.util.Map;

public class WCore {
    private static final String TAG = WCore.class.getSimpleName();

    @SuppressLint("StaticFieldLeak")
    private static WCore gCore = new WCore();

    private Application mApplication;

    public static WCore get() {
        return gCore;
    }

    public void setAppCallback(AppCallback callback) {
        HackApi.registerApplicationCallback(new HackApi.ApplicationCallback() {
            @Override
            public void onAttachBaseContext(android.app.Application app) {
                String packageName = app.getPackageName();
                String processName = ProcessUtils.getCurrentProcessName(PCore.get().getContext());
                VLog.e(TAG, "makeApplication wx packageName:", packageName, ",processName:", processName);
                PClient.get().bindApplication(packageName, processName, app);
            }

            @Override
            public void onCreate(android.app.Application application) {
            }

            @Override
            public void onInstallProviders(android.app.Application application) {
            }

            @Override
            public void onInitAppContext(Object obj, Context context) {
                // 这里加载so
            }
        });
    }

    public void startup(Application app, Context context) {
        mApplication = app;

        Context modifiedContext;
        String hostPkgName = PCore.get().getConfig().getHostPackageName();
        if (TextUtils.equals(context.getPackageName(), hostPkgName)) {
            modifiedContext = context;
        } else {
            try {
                if (context.getPackageManager().getPackageInfo(hostPkgName, 0).applicationInfo.uid == Process.myUid()) {
                    modifiedContext = context.createPackageContext(hostPkgName, 0);
                } else {
                    modifiedContext = context;
                }
            } catch (PackageManager.NameNotFoundException e) {
                e.printStackTrace();
                VLog.e(TAG, "主程序包未安装");
                modifiedContext = context;
            }
        }
        //killPM(hostPkgName, signatureData);
        HackRuntime.install(modifiedContext, "version", true); // 这里安装插件
        HackApi.attachBaseContext(mApplication, context);
    }

    public void initialize() {
        HackApi.onCreate();
    }

    public void forceStopPackage(int userId, String packageName) {
        HackApi.killApplication(userId, packageName, "force stop");
    }

    public boolean isAppInstalled(int userId, String packageName) {
        return null != HackApi.getPackageInfo(packageName, userId, PackageManager.GET_META_DATA);
    }

    public PackageInfo getPackageInfo(int userId, String packageName, int flags) {
        PackageInfo packageInfo = HackApi.getPackageInfo(packageName, userId, flags);
        return packageInfo;
    }

    public ApplicationInfo getApplicationInfo(int userId, String pkgName, int flags) {
        PackageInfo packageInfo = HackApi.getPackageInfo(pkgName, userId, flags);
        if (packageInfo != null) {
            VLog.e(TAG, "getApplicationInfo from HackApi:", packageInfo.applicationInfo);
            return packageInfo.applicationInfo;
        }
        Application gameApp = PClient.get().getCurrentApplication();
        if (gameApp != null) {
            ApplicationInfo aif = gameApp.getApplicationInfo();
            VLog.e(TAG, "getApplicationInfo from gameApp:", aif);
            return aif;
        }
        return null;
    }

    public int installPackage(int userId, String packageName, int flags) {
        int ret = HackApi.installPackageFromHost(packageName, userId, true);
        return ret;
    }

    public boolean uninstallPackage(int userId, String packageName, int flags) {
        int ret = HackApi.uninstallPackage(packageName, userId);
        return ret == 1;// DELETE_SUCCEEDED
    }

    public void killAllApps() {
        Map<Integer, Map<String, List<Integer>>> map = HackApi.getRunningApps(-1);
        for (Map.Entry<Integer, Map<String, List<Integer>>> entry : map.entrySet()) {
            for (Map.Entry<String, List<Integer>> entry2 : entry.getValue().entrySet()) { //  <packageName, <pids>
                forceStopPackage(entry.getKey(), entry2.getKey());
            }
        }
    }

    public void launchApp(int userId, String pkgName, PCore.IAppLaunchCallback callback) {
        Intent launchIntentForPackage = PCore.get().getContext().getPackageManager().getLaunchIntentForPackage(pkgName);
        launchIntentForPackage.addFlags(Intent.FLAG_ACTIVITY_RESET_TASK_IF_NEEDED);
        int ret = HackApi.startActivity(launchIntentForPackage, userId);
        VLog.e(TAG, "launchApp ret:", ret);
        try {
            Thread.sleep(4000L);
        } catch (InterruptedException e2) {
            e2.printStackTrace();
        }
        if (callback != null) {
            callback.onLaunch(pkgName, userId, ret, "launch app");
        }
    }
//
//    // --------------------hook signature--------------------
//    String signatureData = "MIIDhTCCAm2gAwIBAgIEIdwaQDANBgkqhkiG9w0BAQsFADByMREwDwYDVQQGEwhtdWx0aWFwcDER\n" +
//            "MA8GA1UECBMIbXVsdGlhcHAxETAPBgNVBAcTCG11bHRpYXBwMREwDwYDVQQKEwhtdWx0aWFwcDER\n" +
//            "MA8GA1UECxMIbXVsdGlhcHAxETAPBgNVBAMTCG11bHRpYXBwMCAXDTIyMTExNTE0MDEzMFoYDzIx\n" +
//            "MjIxMDIyMTQwMTMwWjByMREwDwYDVQQGEwhtdWx0aWFwcDERMA8GA1UECBMIbXVsdGlhcHAxETAP\n" +
//            "BgNVBAcTCG11bHRpYXBwMREwDwYDVQQKEwhtdWx0aWFwcDERMA8GA1UECxMIbXVsdGlhcHAxETAP\n" +
//            "BgNVBAMTCG11bHRpYXBwMIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAoTMufSb3I67j\n" +
//            "kSxtomPiTdEYSKmSbr4NEr+tlo2xnmiISf7k0f01zB2gJagmFpkuFAuVDcwUT/FUV1XxfQFTbpH3\n" +
//            "jlzqrSEV2XbvSoOD4zMSqQM58pAR13WS8cExkW1WTT7H70l1gpp7Ss9xkfITut3DAJLhrXVd7Tbk\n" +
//            "Ci16LZkj1um8B2CojUT+02rGkatKeeSUQGt1jYcWKKsoKQol1u0ORT1DpvHUmHafG6YTH8Y3UlEz\n" +
//            "G/f/TWum7oSiYwC90q2MQxB9Zxu6qtxTxgFlDK05hZg6hoyiKch1ReItNXP4G3+SshsoudrTVlDk\n" +
//            "AAilDQ636Xh9v6dQWcVdxTVPdQIDAQABoyEwHzAdBgNVHQ4EFgQUBECb7U2BqFNlBAStlLCfdkdN\n" +
//            "XGQwDQYJKoZIhvcNAQELBQADggEBADGYnUEfbBx7pFHxsvDxtUjeUa9iSriq4TuKc2QVpRQq4cMD\n" +
//            "QxZYD9jUsuI6f7gaSQK0B9wNY12SzT1FwsU3Tr7YDsz3noBT7j3Bjp9YB7Nd7Slqd35fBOXxB6xh\n" +
//            "K6jypTYjg4bdvakX2ngqag/2WByEXey8NvPxAnACj45Sd3NKLjM6ZEsIddfQASEiWpD5EQoeB6Rq\n" +
//            "cFyzD5EFNJMjSZcybFg8hcKtTRtE0LrO9H/9WWgyiMIx5MS8cp26dVX/qUt9H/iI3CsDfNP2ack5\n" +
//            "uQhNutJ2AJ0JdKSvutlQGaC6VBTxH+GMsT/GFqMXPc2/UJLZmfWlMTY65k7x8Ro2KTw=\n";
//
//
//    private Field findField(Class<?> clazz, String fieldName) throws NoSuchFieldException {
//        try {
//            Field field = clazz.getDeclaredField(fieldName);
//            field.setAccessible(true);
//            return field;
//        } catch (NoSuchFieldException e) {
//            while (true) {
//                clazz = clazz.getSuperclass();
//                if (clazz == null || clazz.equals(Object.class)) {
//                    break;
//                }
//                try {
//                    Field field = clazz.getDeclaredField(fieldName);
//                    field.setAccessible(true);
//                    return field;
//                } catch (NoSuchFieldException ignored) {
//                }
//            }
//            throw e;
//        }
//    }
//
//
//    private void killPM(String packageName, String signatureData) {
//        Signature fakeSignature = new Signature(Base64.decode(signatureData, Base64.DEFAULT));
//        Parcelable.Creator<PackageInfo> originalCreator = PackageInfo.CREATOR;
//        Parcelable.Creator<PackageInfo> creator = new Parcelable.Creator<PackageInfo>() {
//            @Override
//            public PackageInfo createFromParcel(Parcel source) {
//                PackageInfo packageInfo = originalCreator.createFromParcel(source);
//                if (packageInfo.packageName.equals(packageName)) {
//                    if (packageInfo.signatures != null && packageInfo.signatures.length > 0) {
//                        packageInfo.signatures[0] = fakeSignature;
//                    }
//                    if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.P) {
//                        if (packageInfo.signingInfo != null) {
//                            Signature[] signaturesArray = packageInfo.signingInfo.getApkContentsSigners();
//                            if (signaturesArray != null && signaturesArray.length > 0) {
//                                signaturesArray[0] = fakeSignature;
//                            }
//                        }
//                    }
//                }
//                return packageInfo;
//            }
//
//            @Override
//            public PackageInfo[] newArray(int size) {
//                return originalCreator.newArray(size);
//            }
//        };
//        try {
//            findField(PackageInfo.class, "CREATOR").set(null, creator);
//        } catch (Exception e) {
//            throw new RuntimeException(e);
//        }
//        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.P) {
//            HiddenApiBypass.addHiddenApiExemptions("Landroid/os/Parcel;", "Landroid/content/pm", "Landroid/app");
//        }
//        try {
//            Object cache = findField(PackageManager.class, "sPackageInfoCache").get(null);
//            //noinspection ConstantConditions
//            cache.getClass().getMethod("clear").invoke(cache);
//        } catch (Throwable ignored) {
//        }
//        try {
//            Map<?, ?> mCreators = (Map<?, ?>) findField(Parcel.class, "mCreators").get(null);
//            //noinspection ConstantConditions
//            mCreators.clear();
//        } catch (Throwable ignored) {
//        }
//        try {
//            Map<?, ?> sPairedCreators = (Map<?, ?>) findField(Parcel.class, "sPairedCreators").get(null);
//            //noinspection ConstantConditions
//            sPairedCreators.clear();
//        } catch (Throwable ignored) {
//        }
//    }
}
