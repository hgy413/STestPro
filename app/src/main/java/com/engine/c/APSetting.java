package com.engine.c;

import com.aimline.pro.client.core.SettingConfig;
import com.hj.assistpro.MainApp;
import com.hj.assistpro.utils.Contants;

public class APSetting extends SettingConfig {

    @Override
    public String getHostPackageName() {
        //return BuildConfig.APPLICATION_ID;
        return MainApp.getApp().getPackageName(); // 这里不能使用BuildConfig.APPLICATION_ID，因为会被写成一个固定字符
    }

    @Override
    public String getGamePackageName() {
        return Contants.GAME_PKGNAME;
    }

    @Override
    public String getLibName(boolean bit64) {
        if (bit64) {
            return "scpro64";
        } else {
            return "scpro";
        }
    }
}
