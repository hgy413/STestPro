package com.aimline.pro.client.hook;

import android.content.Context;
import android.net.ConnectivityManager;
import android.net.NetworkCapabilities;
import android.net.NetworkInfo;

import com.aimline.pro.base.BinderInvocationProxy;
import com.aimline.pro.base.MethodProxy;
import com.aimline.pro.helper.utils.Reflect;

import java.lang.reflect.Method;

import mirror.android.net.IConnectivityManager;

public class ConnectivityStub extends BinderInvocationProxy {
    private static final String TAG = "ConnectivityStub";

    public ConnectivityStub() {
        super(IConnectivityManager.Stub.asInterface, Context.CONNECTIVITY_SERVICE);
    }

    @Override
    protected void onBindMethods() {
        super.onBindMethods();
        addMethodProxy(new GetNetworkCapabilities());

        // 仅在android10以下可能有效
        addMethodProxy(new GetActiveNetworkInfo());
    }

    private static class GetNetworkCapabilities extends MethodProxy {

        @Override
        public String getMethodName() {
            return "getNetworkCapabilities";
        }

        @Override
        public Object afterCall(Object who, Method method, Object[] args, Object result) throws Throwable {
            NetworkCapabilities networkCapabilities = (NetworkCapabilities) result;
            if (networkCapabilities != null) {
                boolean hasTransport = networkCapabilities.hasTransport(NetworkCapabilities.TRANSPORT_VPN);
                //VLog.e(TAG, "getNetworkCapabilities hasTransport:" + hasTransport);
                if (hasTransport) {
                    // 移除 VPN 连接类型
                    Reflect.on(networkCapabilities).call("removeTransportType", NetworkCapabilities.TRANSPORT_VPN);
                }
            }
            return super.afterCall(who, method, args, result);
        }
    }

    private static class GetActiveNetworkInfo extends MethodProxy {
        @Override
        public String getMethodName() {
            return "getActiveNetworkInfo";
        }

        @Override
        public Object afterCall(Object who, Method method, Object[] args, Object result) throws Throwable {
            NetworkInfo networkInfo = (NetworkInfo) result;
            if (networkInfo != null && networkInfo.getType() == ConnectivityManager.TYPE_VPN) {
                Reflect.on(networkInfo).call("setType", ConnectivityManager.TYPE_WIFI);
            }
            return super.afterCall(who, method, args, result);
        }
    }
}
