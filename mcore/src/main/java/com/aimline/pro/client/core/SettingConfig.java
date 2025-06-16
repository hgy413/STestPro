package com.aimline.pro.client.core;


public abstract class SettingConfig {
    public abstract String getHostPackageName();

    public abstract String getGamePackageName();

    public abstract String getLibName(boolean bit64);

    public String getBinderProviderAuthority() {
        if (PCore.get().isWXMoon()) {
            return getHostPackageName() + ".virtual.service.WXBinderProvider";
        } else if(PCore.get().isMeta()){
            return getHostPackageName() + ".virtual.service.MDBinderProvider";
        } else {
            return getHostPackageName() + ".virtual.service.BinderProvider";
        }
    }

    public String getMainBinderProviderAuthority() {
        return getHostPackageName() + ".virtual.service.MainBinderProvider";
    }
}
