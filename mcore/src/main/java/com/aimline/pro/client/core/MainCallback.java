package com.aimline.pro.client.core;

import android.os.Bundle;

public interface MainCallback {

    MainCallback EMPTY = new MainCallback.EmptyMainDelegate();

    class EmptyMainDelegate implements MainCallback {

        @Override
        public Bundle invokeFromAnyWhere(Bundle param) {
            return null;
        }
    }

    Bundle invokeFromAnyWhere(Bundle param);
}
