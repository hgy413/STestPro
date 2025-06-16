package com.aimline.pro.client.hook;

import android.content.ComponentName;
import android.content.Intent;

import com.aimline.pro.base.MethodProxy;
import com.aimline.pro.client.core.PCore;
import com.aimline.pro.helper.utils.VLog;

import java.lang.reflect.Method;

public class StartServiceProxy extends MethodProxy {
    private static final String TAG = "SSVPXY";
    @Override
    public String getMethodName() {
        return "startService";
    }

//    private static final Set<String> loggedServices = new HashSet<>();
    @Override
    public Object call(Object who, Method method, Object... args) throws Throwable {
//        if (loggedServices.isEmpty()) {
//            loggedServices.add("com.google.android.chimera.container.MODULE_SCAN");// 这个应该不需要拦截，只放过它不会有问题
//            loggedServices.add("com.google.android.chimera.container.IntentOperationService.MODULE_SPECIFIC"); // 这个有问题，必须拦截，拦了就不会出现 android.permission.UWB_PRIVILEGED
//            loggedServices.add("com.google.android.chimera.IntentOperation.NEW_MODULE");
//            loggedServices.add("com.google.android.chimera.FileApkManager.DELETE_UNUSED_FILEAPKS");
//            loggedServices.add("com.google.android.chimera.MODULE_CONFIGURATION_CHANGED");
//            loggedServices.add("com.google.android.chimera.container.REQUEST_FEATURES");
//            loggedServices.add("com.google.android.chimera.container.NEW_MODULE_FINALIZE");
//        }
        try {
            Intent service = new Intent((Intent) args[1]);
            if (PCore.get().isWXMoon() && service.toString().contains("com.google.android.gms")) { // wxmoon全拦截
                VLog.e(TAG, "startService return null");
                return null;
            }
//            if (!service.toString().contains("IntentOperationService.NO_OP")) {
//                if (service.toString().contains("com.google.android.gms.chimera")
//                        || service.toString().contains("com.google.android.chimera")) {
//                    if (!loggedServices.contains(service.getAction())) {
//                        //loggedServices.add(service.getAction());
//                        //Log.e(TAG, "startService:" + service.toString());
//                    }
//                }
//            }

            // 可以减少 UWB_PRIVILEGED 错误弹框，测试android14 s23u google 登陆正常
            if (service.toString().contains("com.google.android.chimera.container.IntentOperationService.MODULE_SPECIFIC")) {
                VLog.e(TAG, "startService: return null:", service.toString());
                return null;
            }

        } catch (Exception e) {
            VLog.e(TAG, "", e);
        }

        return super.call(who, method, args);
    }
}
