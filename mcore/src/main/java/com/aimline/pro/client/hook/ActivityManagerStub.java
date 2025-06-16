package com.aimline.pro.client.hook;

import android.accounts.Account;
import android.app.IServiceConnection;
import android.content.Context;
import android.content.Intent;

import android.os.Binder;
import android.os.Bundle;
import android.os.IInterface;
import android.os.RemoteException;

import com.aimline.pro.base.BinderInvocationStub;
import com.aimline.pro.base.MethodInvocationProxy;
import com.aimline.pro.base.MethodInvocationStub;
import com.aimline.pro.base.MethodProxy;
import com.aimline.pro.client.PClient;
import com.aimline.pro.client.core.PCore;
import com.aimline.pro.client.ipc.MainCall;
import com.aimline.pro.helper.compat.BuildCompat;
import com.aimline.pro.helper.utils.Reflect;
import com.aimline.pro.helper.utils.VLog;
import com.google.android.play.core.integrity.protocol.IIntegrityService;
import com.google.android.play.core.integrity.protocol.IIntegrityServiceCallback;
import com.google.android.play.core.integrity.protocol.IRequestDialogCallback;

import java.lang.reflect.Method;
import java.util.ArrayList;
import java.util.HashMap;

import mirror.android.app.ActivityManagerNative;
import mirror.android.app.ActivityManagerOreo;
import mirror.android.app.IActivityManager;
import mirror.android.app.IServiceConnectionO;
import mirror.android.os.ServiceManager;
import mirror.android.util.Singleton;

public class ActivityManagerStub extends MethodInvocationProxy<MethodInvocationStub<IInterface>> {
    private static final String TAG = "AMSTB";
    public ActivityManagerStub() {
        super(new MethodInvocationStub<>(ActivityManagerNative.getDefault.call()));
    }

    @Override
    public void inject() {
        try {
            if (BuildCompat.isOreo()) {
                //Android Oreo(8.X)
                Object singleton = ActivityManagerOreo.IActivityManagerSingleton.get();
                Singleton.mInstance.set(singleton, getInvocationStub().getProxyInterface());
            } else {
                if (ActivityManagerNative.gDefault.type() == IActivityManager.TYPE) {
                    ActivityManagerNative.gDefault.set(getInvocationStub().getProxyInterface());
                } else if (ActivityManagerNative.gDefault.type() == Singleton.TYPE) {
                    Object gDefault = ActivityManagerNative.gDefault.get();
                    Singleton.mInstance.set(gDefault, getInvocationStub().getProxyInterface());
                }
            }
            BinderInvocationStub hookAMBinder = new BinderInvocationStub(getInvocationStub().getBaseInterface());
            hookAMBinder.copyMethodProxies(getInvocationStub());
            ServiceManager.sCache.get().put(Context.ACTIVITY_SERVICE, hookAMBinder);
        } catch (Exception e) {
            VLog.e(TAG, "", e);
        }
    }

    @Override
    protected void onBindMethods() {
        super.onBindMethods();
        addMethodProxy(new StartActivityProxy());
        addMethodProxy(new StartServiceProxy());

        addMethodProxy(new BindService());
        addMethodProxy(new BindIsolatedService());
        addMethodProxy(new BindServiceInstance());
    }

    private static class BindServiceInstance extends BindIsolatedService {
        @Override
        public String getMethodName() {
            return "bindServiceInstance";
        }
    }

    private static class BindIsolatedService extends BindService {

        @Override
        public String getMethodName() {
            return "bindIsolatedService";
        }
    }

    private static class IntegrityService extends IIntegrityService.Stub {

        @Override
        public void test() throws RemoteException {

        }

        @Override
        public void c(Bundle bundle, IIntegrityServiceCallback callback) throws RemoteException {
            if (isEnablePlayStore) {
                VLog.e(TAG, "isEnablePS cb main");
                Bundle mainBundle = new Bundle();
                mainBundle.putBundle("param", bundle);
                mainBundle.putBinder("callback", callback.asBinder());
                mainBundle.putString("method", "requestToken");
                MainCall.invoke(mainBundle);
            } else {
//                int errorArray[] = {
//                        -100,// INTERNAL_ERROR 未知内部错误
//                        -1, // 设备上安装的 Play 商店版本可能太低，并且 Integrity API 不可用
//                        -6, // PLAY_SERVICES_NOT_FOUND Play 服务不可用或需要更新
//                        -12,// GOOGLE_SERVER_UNAVAILABLE 未知内部 Google 服务器错误
//                        -14,// PLAY_STORE_VERSION_OUTDATED Google Play 商店应用需要更新
//                        -17// REQUEST_HASH_TOO_LONG 提供的 requestHash 过长。requestHash 的长度必须少于 500 个字符
//                };
                VLog.e(TAG, "isEnablePS cb direct");
                Bundle res = new Bundle();
                res.putString("token", null);
                res.putLong("request.token.sid", 0);
                res.putInt("error", -12);
                callback.a(res);
            }
//            Log.e("LicenseClientV3", "c:" + bundle.getString("package.name"), new Exception());
//            if (callback != null) {
//                Bundle res = new Bundle();
//                String integrityToken = "eyJhbGciOiJBMjU2S1ciLCJlbmMiOiJBMjU2R0NNIn0.Y8YtFTXoy-ES6ZrWH25Z4xwJJXqe8taNnPJ450-7GbB3gbTxjGMfSg.rcF1qFJIH6pb6MeR._modA0WSNw3LXdyPomF0BYTTCKoc8NJTmDcTKXlLuYwF7IrLRsYNP8kYIJoJ4F_Ip92n1Tgbp4uUA0fbEPZiCqgs9M4qnGt54xmwBxntRXe1CZoAwVCMOxz2ceFl_G2GuMlTT42WOyw1VPebKTx0EnDkAmCZ3bRbfJFsowJXOmg1cEqvLBg5TvI3Cz2TFqrHsJnHchsQ_xXt9XjTyh9zq490Gk0-04r42bce0sMIfG0hiJkxuJXBB-WH-mSQp_KGqgGjJi-9Q0gvvMrBqqmeKQjNjvmgBhK6EEf0kxiPu0b-s34JpBfAo30V_Dhdn6nb5dJqjSQmUuEH7YWPKuc0XWx2jwUGLrsQ1AiBm7Zhs_iPHavZFfJX7FwklijVL1ngSWPyPZnCnfMGzIYoI9EXIin3W3ZjTWhEcKbFscs1PLk_JTlUtkvk5CU0wYzS0jnRWgtFYssdciqGAVpTAlDICwkV4OZJZ4WF-bmKYDpryrPpc4sr84E3UtRvCyzGRaMWNXQbTPoFeP90dNmMLwyvxBXmWTPnu27fvpSKTHAlX0ziXQSMwEYbDSJKOyJzvk2mRUIbp8vZXFBXuUIjXUUc7EPbEOgUYjFn7fnQeON4ZIHHnFYNzyt5tK-HUvrmsMBHVG4AazG127DlmvqrwTOLPj3_JnHfJfBmqwm_v3pIhhXz0DZ1ASAx0rZ17S36EKYyj0jP_T7Z1Jh_cQ0_e3xPxN9wE41IOdv7_KO1pn7QjqHdE0VN3NML7ZbVevpyywA0BG1-33QonHjD2CxQ_fEpW13sKlRHH11k5p1aGP_r_Juf1bIuJtcFCmFWc1tV3Rr1qTjo3Z8HMiAw30YfAAvatxc9lE6HAfpsXkx3bJR7VSRM3NB6OPJHQzB62uWbZI8aJktU8bH3AqmOVKLTpGylu1NBT-9f1XWC0Ijg6kSRvKWQHK3z6Aqgwy_gEtDnADkNwkJUYT-zkXJZwYuEOVyQMo5EHOx6jQhnx6iBDlMsgElzuTe1esVCsZ4H2AXyzYIOkJGskQuuUyK7z4a7cBkQxvM8mULBaamRFWXDq-N_Ox6X6o8XcSg64vtihTCCoKstxHsRu7JN0bjFyYnZx-Aqx-slktm7kEbl3p9X_u9kHozyyb9XbF8CEHY8YQhXDj4oaFuwfCKwk3n_ML_YUZe2Kv5YdRSCR2UM0A0eygTZmd6XGo0jVJ7ariA7Amo6nBWK3BlmwSwXHUrVkAroDyEZDs-TDHpQAWr8LxywYbSzFobXzI7I3ricnIJ1pr3hOtLw-TUyPCiIBu4B6aUxyK_c4IxuI2BUurW2Hqm6roPRMkJ4osRW83EmfThC51IzVLhMMDIZSUnqBcCuBYyO3FLY1uSzeHdUMGCf2pjwzYWNvEeaU_QK5vLEG3HW39Xm0TtfjCBcSSOaKphGm7c-DrVqNNJ1mqx4NDKha5cwdpZfQVQA3d4kArM17hIgIyEYQG6B4sEjPugotQJArmItWcYjoRaM08KKUhfaWJrS8YFJ7HJnZ1AjKeh5JIWTlMSU4rHu5PV7CY1Cw8zzchrQNeD_.wR2boI5V_lH9_rfnXENeAw";
//                res.putString("token", integrityToken);
//                res.putLong("request.token.sid", 0);
//                res.putInt("error", 0);
//                callback.a(res);
//            }
        }

        @Override
        public void e(Bundle bundle, IRequestDialogCallback callback) throws RemoteException {
//             VLog.e(TAG, "isEnablePS e:" + callback);
//            if (callback != null) {
//                Bundle res = new Bundle();
//                Intent intent = new Intent();
//                intent.setComponent(new ComponentName(PCore.get().getHostPkg(), "com.aimline.pro.client.stub.IntegrityActivity"));
//                PendingIntent pendingIntent = PendingIntent.getActivity(PCore.get().getContext(), 0, intent, PendingIntent.FLAG_IMMUTABLE);
//                res.putParcelable("dialog.intent", pendingIntent);
//                res.putInt("error", 0);
//                callback.a(res);
//            }
        }
    }

    private static boolean isEnablePlayStore = false;
    private static boolean isSupportPlayStore = false;
    private static boolean isEnablePlayStoreInit = false;
    public static final String issupport_playstore = "issupport_playstore"; // 表示用户支持get token
    public static final String isenable_playstore = "isenable_playstore";// 在issupport_playstore为true时，表示用户本轮是可以激活get token的

    private static class BindService extends MethodProxy {
        @Override
        public String getMethodName() {
            return "bindService";
        }

        @Override
        public Object call(Object who, Method method, Object... args) throws Throwable {
            Intent service = new Intent((Intent) args[2]);
            IServiceConnection conn = (IServiceConnection) args[4];
            if (service != null) {
                //VLog.e(TAG, "isEnablePS = " + isEnablePlayStoreInit + "->" + isEnablePlayStore);
                if ("com.android.vending".equals(service.getPackage()) && service.getAction() != null) {
                    if (!isEnablePlayStoreInit) {
                        String methodName = "isEnablePlayStore";
                        Bundle mainBundle = new Bundle();
                        mainBundle.putString("method", methodName);
                        Bundle ret = MainCall.invoke(mainBundle);
                        if (ret != null && ret.containsKey(issupport_playstore) && ret.containsKey(isenable_playstore)) {
                            isSupportPlayStore = ret.getBoolean(issupport_playstore);
                            isEnablePlayStore = ret.getBoolean(isenable_playstore);
                            isEnablePlayStoreInit = true;// 向主进程请求成功一次
                            VLog.e(TAG, "isEnablePS init = " + isEnablePlayStoreInit + "->" + isSupportPlayStore + "->" + isEnablePlayStore);
                        }
                    }

                    if (isSupportPlayStore) { // 必须放在com.android.vending这一层，这样才只有一个进程调用，上一层有多个进程调用
                        //VLog.e("LicenseClientV3", "bindService:" + service);
                        //VLog.e("LicenseClientV3", "bindService act:" + service.getAction());
                        /*com.google.android.play.core.expressintegrityservice.BIND_EXPRESS_INTEGRITY_SERVICE
                         * com.google.android.play.core.integrityservice.BIND_INTEGRITY_SERVICE
                         * */
                        if (service.getAction().contains("INTEGRITY")) {
                            VLog.e(TAG, "bindService:" + service);
                            if (BuildCompat.isOreo()) {
                                IServiceConnectionO.connected.call(conn, service.getComponent(), new IntegrityService(), false);
                            } else {
                                conn.connected(service.getComponent(), new IntegrityService());
                            }
                            return 1; // 直接返回
                        }

                        if ("com.android.vending.licensing.ILicensingService".equals(service.getAction())) {
                            boolean isIntercept = true;
                            try {
                                HashMap<String, ArrayList<Account>> accountMap = PCore.get().getAccountsByConfig(0, "com.google", "*ALL*");
                                if (accountMap != null && accountMap.size() > 0) {
                                    isIntercept = false; // 有帐号时，就不再需要拦截了
                                }
                            } catch (Exception e) {
                                //
                            }

                            VLog.e(TAG, "isIntercept:" + isIntercept);
                            if (isIntercept) {
                                try {
                                    Object licenseCheckState = Reflect.on("com.pairip.licensecheck3.LicenseClientV3", PClient.get().getClassLoader()).get("licenseCheckState");
                                    Reflect.on("com.pairip.licensecheck3.LicenseClientV3", PClient.get().getClassLoader()).set("licenseCheckState", licenseCheckState.getClass().getEnumConstants()[1]);
                                    Bundle responsePayload = new Bundle();
                                    //responsePayload.putString("LICENSE_DATA", "eyJhbGciOiJSUzI1NiIsInR5cCI6IkpXVCJ9.eyJpYXQiOjE3MTM4Mzc3NzQsImFwcFNwZWNpZmljVXNlcklkIjoiQU5sT0hRT0xxSUtlK015UDVsd1AzcUdRVGtzSHJTOW9mdz09IiwicGFja2FnZU5hbWUiOiJjb20ubWluaWNsaXAuY2Fycm9tIn0.hXZxu4T8O9c_trTARzuh64bYQTnZcl6fycoboxnagcEibYYG7DTDI1bgnHWLB_oFWew1Jy7TmL4n6U2AL6ktv3rrZZerx8ao17QIeeqf0lzLp7XOOfO7QbHcl0yjOusCFNzSuHkR2BW5OIYjWMIxbz371ExuMw1aXnLeNi5dLnxrdj71UjLxapgtvj6gHe7RJ6-5aqg8DLkNuE4h90Wa4Bna33wTNbhMaMp3wIm2PcLpK8zaZEZmUKbIaY2xNGLLfq7jiyjek4h6d6uqRy4HaPrN4Fgfne5xAOCvHtOB4NLNf9A2xnM3ugzlUkaaxMPZiGPucHZkyzkDHVMW3VXpsA");
                                    responsePayload.putString("LICENSE_DATA", "eyJhbGciOiJSUzI1NiIsInR5cCI6IkpXVCJ9.eyJpYXQiOjE3MTQwNTYyNjQsImFwcFNwZWNpZmljVXNlcklkIjoiQU5sT0hRTTFmMnZyNjNSanhOWmpHRVFqYVhMSFhEUm1adz09IiwicGFja2FnZU5hbWUiOiJjb20ubWluaWNsaXAuY2Fycm9tIn0.Cwx8N_Um_kwGrQ9Ye3Q6QX5ha_72axvmwrqAroc2knRTO2_KAtd4UnRVWR49XN99dUQdX5dpeOTAqFrug9I0eD531lZCBrjqDwKneZzOJInRATA88s9YwXw_ocluTjhfYOMMh888rQlEn42tJBGSPN3Ltk2Chb0VGoDA8kUKSXFpQUntcNxhg67Q5-mhgWjKx5Ldp7OASThi5doE0Ie85qzHrIl_brn1X_NOWKgVqDACZIr0kfOwzTEqBzK8zTcRpg-mw_5FKKGs_m-NnVG4KFUwfMA_VKf1pMxgQRwMs53uEnBpi4OdTIVa1iyY2E8pXMt-BYANGAe1HYgzCAoh8g");
                                    Reflect.on("com.pairip.licensecheck3.LicenseClientV3", PClient.get().getClassLoader()).set("responsePayload", responsePayload);
                                    if (BuildCompat.isOreo()) {
                                        IServiceConnectionO.connected.call(conn, service.getComponent(), new Binder(), false);
                                    } else {
                                        conn.connected(service.getComponent(), new Binder());
                                    }
                                } catch (Throwable e) {
                                    //
                                }
                            }
                            return 1;
                        }
                    }
                }
            }
            return super.call(who, method, args);
        }
    }

    @Override
    public boolean isEnvBad() {
        return ActivityManagerNative.getDefault.call() != getInvocationStub().getProxyInterface();
    }

}
