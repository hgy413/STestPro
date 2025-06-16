package com.aimline.pro.emu;

import static com.aimline.pro.client.ProNEngine.native_get;

public class PropertiesGet {
    public static String getString(String key){
        return native_get(key);
    }
}
