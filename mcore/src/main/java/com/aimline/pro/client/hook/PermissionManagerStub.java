package com.aimline.pro.client.hook;

import android.content.pm.PackageManager;
import android.os.IInterface;


import com.aimline.pro.GmsSupport;
import com.aimline.pro.base.BinderInvocationProxy;
import com.aimline.pro.base.BinderInvocationStub;
import com.aimline.pro.base.ReplaceFirstPkgMethodProxy;
import com.aimline.pro.base.StaticMethodProxy;
import com.aimline.pro.client.core.PCore;
import com.aimline.pro.helper.compat.BuildCompat;
import com.aimline.pro.helper.utils.Reflect;
import com.aimline.pro.helper.utils.VLog;

import java.lang.reflect.Method;

import mirror.android.app.ActivityThread;
import mirror.android.permission.IPermissionManager;


public class PermissionManagerStub extends BinderInvocationProxy {
    private static final String TAG = "PMSTUB";

    public PermissionManagerStub() {
        super(IPermissionManager.Stub.asInterface, "permissionmgr");
    }

    @Override
    public void inject() {
        final IInterface hooked = getInvocationStub().getProxyInterface();
        ActivityThread.sPermissionManager.set(hooked);

        try {
            Object mPermissionManager = Reflect.on(PCore.getPM()).field("mPermissionManager").get();
            Object packagemanager = PCore.getPM();
            if (BuildCompat.isS()) {
                packagemanager = mPermissionManager;
                mPermissionManager = Reflect.on(mPermissionManager).field("mPermissionManager").get();
            }
            if (mPermissionManager != hooked) {
                Reflect.on(packagemanager).set("mPermissionManager", hooked);
            }
        } catch (Exception e) {
            e.printStackTrace();
        }

        BinderInvocationStub hookBinder = new BinderInvocationStub(getInvocationStub().getBaseInterface());
        hookBinder.copyMethodProxies(getInvocationStub());
        hookBinder.replaceService("permissionmgr");
    }

    @Override
    protected void onBindMethods() {
        super.onBindMethods();
        // Don't let the GMS crash.
        addMethodProxy(new StaticMethodProxy("addOnPermissionsChangeListener") {
            @Override
            public Object call(Object who, Method method, Object... args) {
                VLog.e(TAG, "addOnPermissionsChangeListener call");
                return 0;
            }
        });
        addMethodProxy(new StaticMethodProxy("removeOnPermissionsChangeListener") {
            @Override
            public Object call(Object who, Method method, Object... args) {
                VLog.e(TAG, "removeOnPermissionsChangeListener call");
                return 0;
            }
        });
        addMethodProxy(new StaticMethodProxy("addPermission") {
            @Override
            public Object call(Object who, Method method, Object... args) {
                VLog.e(TAG, "addPermission call");
                return true;
            }
        });
        addMethodProxy(new StaticMethodProxy("checkPermission") {
            @Override
            public Object call(Object who, Method method, Object... args) throws Throwable {
                /**
                 * public int checkPermission(String permName, String pkgName, int userId)
                 */
                try {
                    String permission = (String) args[0];
                    String pkgName = (String)args[1];
                    VLog.e(TAG, "permission:", permission, ",pkgName:", pkgName);
                    if ("android.permission.INTERACT_ACROSS_USERS".equals(permission)
                            || "android.permission.INTERACT_ACROSS_USERS_FULL".equals(permission)) {
                        return PackageManager.PERMISSION_DENIED;
                    }

                    if (GmsSupport.isGoogleAppOrService(pkgName) && GmsSupport.PERMISSION_FORCE_GRANT.contains(permission)) {
                        return PackageManager.PERMISSION_GRANTED;
                    }
                } catch (Exception e) {
                    //
                }

                return super.call(who, method, args);
            }
        });
        addMethodProxy(new ReplaceFirstPkgMethodProxy("shouldShowRequestPermissionRationale"));
    }

    @Override
    public boolean isEnvBad() {
        return false;
    }
}

