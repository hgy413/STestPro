package com.aimline.pro.client.hook;

import android.util.Log;

import com.aimline.pro.base.MethodInvocationProxy;
import com.aimline.pro.base.MethodInvocationStub;
import com.aimline.pro.base.MethodProxy;

import java.lang.reflect.Method;
import java.util.HashSet;
import java.util.Set;

import mirror.libcore.io.ForwardingOs;
import mirror.libcore.io.Libcore;

public class LibCoreStub extends MethodInvocationProxy<MethodInvocationStub<Object>> {

    public LibCoreStub() {
        super(new MethodInvocationStub<Object>(getOs()));
    }

    private static Object getOs() {
        Object os = Libcore.os.get();
        if (ForwardingOs.os != null) {
            Object posix = ForwardingOs.os.get(os);
            if (posix != null) {
                os = posix;
            }
        }
        return os;
    }

    @Override
    protected void onBindMethods() {
        super.onBindMethods();
//        addMethodProxy(new MethodProxy() {
//            @Override
//            public String getMethodName() {
//                return "remove";
//            }
//
//            @Override
//            public Object call(Object who, Method method, Object... args) throws Throwable {
//                String path = (String) args[0];
//                if (path.contains("BPM-GooglePlay-Gold-Release-Module")) {
//                    Log.e("MyTest", "remove:" + path);
//                    return true;
//                }
//                return super.call(who, method, args);
//            }
//        });
//        addMethodProxy(new MethodProxy() {
//            @Override
//            public String getMethodName() {
//                return "android_getaddrinfo";
//            }
//            @Override
//            public Object call(Object who, Method method, Object... args) throws Throwable {
//                if (args[0] instanceof String) {
//                    String host = (String) args[0];
//                    // 检查host是否为IP地址
//                    if (!isIPAddress(host)) {
//                        // 如果不是IP地址，检查是否是广告域名
//                        if (isAdDomain(host)) {
//                            Log.e("MyTest", "host(match):" + host);
//                            // 是广告域名，返回无效的IP地址或抛出异常
//                            args[0] = "www.google.com";
//                        } else {
//                            Log.e("MyTest", "host(not ip):" + host);
//                        }
//                    } else {
//                        Log.e("MyTest", "host(ip):" + host);
//                    }
//                }
//                return super.call(who, method, args);
//            }
//        });
    }

    private boolean isIPAddress(String host) {
        // 简单的正则表达式检查一个字符串是否可能是一个IPv4或IPv6地址
        return host.matches(
                "^(([0-9]|[1-9][0-9]|1[0-9]{2}|2[0-4][0-9]|25[0-5])\\.){3}([0-9]|[1-9][0-9]|1[0-9]{2}|2[0-4][0-9]|25[0-5])$") ||
                host.matches("^(?:[0-9a-fA-F]{1,4}:){7}[0-9a-fA-F]{1,4}$");
    }

    private Set<String> adDomains;
    private boolean isAdDomain(String host) {
        if (adDomains == null) {
            adDomains = new HashSet<>();
            // AdMob
            adDomains.add("googleads.");
            adDomains.add("pagead.l.doubleclick.net");
            adDomains.add("pagead2.googlesyndication.com");
            // Facebook Audience Network
            adDomains.add("graph.facebook.com");
            adDomains.add("ads.ak.facebook.com");
            // Unity Ads
            adDomains.add("ads.unity3d");
            // InMobi
            adDomains.add("inmobi.");
            // AppLovin
            adDomains.add("applovin.");
            // IronSource
            adDomains.add("supersonicads.");
            // Fyber
            adDomains.add("inner-active.");
            // Tapjoy
            adDomains.add("tapjoy.");
            // AdColony
            adDomains.add("adcolony.");
            // AdColony
            adDomains.add("appsflyer.");
        }
        for (String adDomain : adDomains) {
            if (host.contains(adDomain)) {
                return true;
            }
        }
        return false;
    }

    @Override
    public void inject() {
        Libcore.os.set(getInvocationStub().getProxyInterface());
    }

    @Override
    public boolean isEnvBad() {
        return getOs() != getInvocationStub().getProxyInterface();
    }
}
