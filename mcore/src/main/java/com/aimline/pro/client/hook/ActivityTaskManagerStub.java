package com.aimline.pro.client.hook;

import android.annotation.TargetApi;

import com.aimline.pro.base.BinderInvocationProxy;
import com.aimline.pro.client.core.PCore;
import com.aimline.pro.helper.utils.Reflect;

import mirror.android.app.IActivityTaskManager;
import mirror.android.util.Singleton;

@TargetApi(29)
public class ActivityTaskManagerStub extends BinderInvocationProxy {

    public ActivityTaskManagerStub() {
        super(IActivityTaskManager.Stub.asInterface, "activity_task");
        try {
            Object singleton = Reflect.on("android.app.ActivityTaskManager").field("IActivityTaskManagerSingleton").get();
            Singleton.mInstance.set(singleton, getInvocationStub().getProxyInterface());
        } catch (Throwable e) {
            e.printStackTrace();
        }
    }

    @Override
    protected void onBindMethods() {
        super.onBindMethods();
        addMethodProxy(new StartActivityProxy());
        addMethodProxy(new StartServiceProxy());
    }
}
