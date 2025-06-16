package com.aimline.pro.client.hook;

import android.content.Context;
import android.content.Intent;
import android.content.pm.PackageManager;
import android.content.pm.ResolveInfo;
import android.os.IInterface;

import com.aimline.pro.base.MethodInvocationProxy;
import com.aimline.pro.base.MethodInvocationStub;
import com.aimline.pro.base.MethodProxy;
import com.aimline.pro.client.PClient;
import com.aimline.pro.client.core.PCore;
import com.aimline.pro.helper.compat.ParceledListSliceCompat;
import com.aimline.pro.helper.utils.Reflect;
import com.aimline.pro.helper.utils.VLog;

import java.lang.reflect.Method;
import java.util.Iterator;
import java.util.List;

import mirror.android.app.ActivityThread;
import mirror.android.app.ApplicationPackageManager;
import mirror.android.content.pm.ParceledListSlice;

public final class PackageManagerStub extends MethodInvocationProxy<MethodInvocationStub<IInterface>> {
    private static final String TAG = "PMSB";

    public PackageManagerStub() {
        super(new MethodInvocationStub<>(ActivityThread.sPackageManager.get()));
    }


    @Override
    protected void onBindMethods() {
        super.onBindMethods();

        addMethodProxy(new MethodProxy() {
            @Override
            public String getMethodName() {
                return "queryIntentActivities";
            }

            @Override
            public Object call(Object who, Method method, Object... args) throws Throwable {
                Intent intent = (Intent) args[0];
                if ((intent != null && intent.getDataString() != null && intent.getDataString().contains("fbconnect"))) {
                    VLog.e(TAG, "intent.Data :", intent.getDataString());
                    /* 要过滤所有不符合条件的，只要有一个不符合条件的fbconnect的app，都会失败
                    public static final boolean hasCustomTabRedirectActivity(Context context, String redirectURI) {
                        List<ResolveInfo> list;
                        Intrinsics.checkNotNullParameter(context, "context");
                        Intrinsics.checkNotNullParameter(redirectURI, "redirectURI");
                        PackageManager packageManager = context.getPackageManager();
                        if (packageManager != null) {
                            Intent intent = new Intent();
                            intent.setAction("android.intent.action.VIEW");
                            intent.addCategory("android.intent.category.DEFAULT");
                            intent.addCategory("android.intent.category.BROWSABLE");
                            intent.setData(Uri.parse(redirectURI));
                            list = packageManager.queryIntentActivities(intent, 64);
                        } else {
                            list = null;
                        }
                        if (list == null) {
                            return false;
                        }
                        Iterator<ResolveInfo> it = list.iterator();
                        boolean z = false;
                        while (it.hasNext()) {
                            ActivityInfo activityInfo = it.next().activityInfo;
                            if (!Intrinsics.areEqual(activityInfo.name, "com.facebook.CustomTabActivity") || !Intrinsics.areEqual(activityInfo.packageName, context.getPackageName())) {
                                return false;
                            }
                            z = true;
                        }
                        return z;
                    }
                    * */
                    boolean slice = ParceledListSliceCompat.isReturnParceledListSlice(method);
                    Object _hostResult = method.invoke(who, args);
                    if (_hostResult != null) {
                        List<ResolveInfo> hostResult = (List<ResolveInfo>)
                                (slice ? ParceledListSlice.getList.call(_hostResult)
                                        : _hostResult);
                        if (hostResult != null) {
                            Iterator<ResolveInfo> iterator = hostResult.iterator();
                            while (iterator.hasNext()) {
                                ResolveInfo info = iterator.next();
                                if (info == null || info.activityInfo == null ||!info.activityInfo.packageName.contains(PCore.get().getConfig().getGamePackageName())) {
                                    iterator.remove();
                                }
                            }
                        }
                    }
                    return _hostResult;
                }

                return super.call(who, method, args);
            }
        });

    }


    @Override
    public boolean isEnvBad() {
        return getInvocationStub().getProxyInterface() != ActivityThread.sPackageManager.get();
    }

    @Override
    public void inject() {
        try {
            final IInterface hookedPM = getInvocationStub().getProxyInterface();
            ActivityThread.sPackageManager.set(hookedPM);

            Context systemContext = Reflect.on(PCore.mainThread()).call("getSystemContext").get();
            Object systemContextPm = Reflect.on(systemContext).field("mPackageManager").get();
            if (systemContextPm != null) {
                Reflect.on(systemContext).field("mPackageManager").set("mPM", hookedPM);
            }
            // 必须带上这个，才能拦截 queryIntentActivities
            PackageManager originPm = PClient.get().getCurrentApplication().getPackageManager();
            ApplicationPackageManager.mPM.set(originPm, hookedPM);
        } catch (Throwable e) {
            VLog.e(TAG, "", e);
        }
    }
}
