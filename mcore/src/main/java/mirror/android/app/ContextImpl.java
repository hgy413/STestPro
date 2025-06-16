package mirror.android.app;


import android.content.Context;
import android.content.pm.PackageManager;

import mirror.MethodParams;
import mirror.RefClass;
import mirror.RefMethod;
import mirror.RefObject;

public class ContextImpl {
    public static Class<?> TYPE = RefClass.load(ContextImpl.class, "android.app.ContextImpl");
    @MethodParams({Context.class})
    public static RefObject<String> mBasePackageName;
    public static RefObject<Object> mPackageInfo;
    public static RefObject<PackageManager> mPackageManager;

    public static RefMethod<Context> getReceiverRestrictedContext;

    @MethodParams({Context.class})
    public static RefMethod<Void> setOuterContext;

    public static RefMethod<Object> getAttributionSource;
    public static RefObject<Object> mAttributionSource;

    public static Object getAttributionSource(Object obj) {
        RefMethod<Object> field = getAttributionSource;
        if (field != null) {
            return field.call(obj, new Object[0]);
        }
        return null;
    }

    public static Object mAttributionSource(Object obj) {
        RefObject<Object> field = mAttributionSource;
        if (field != null) {
            return field.get(obj);
        }
        return null;
    }

    public static void mAttributionSource(Object obj, Object obj2) {
        RefObject<Object> field = mAttributionSource;
        if (field != null) {
            field.set(obj, obj2);
        }
    }
}
