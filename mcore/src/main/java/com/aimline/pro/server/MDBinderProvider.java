package com.aimline.pro.server;

import android.content.ContentProvider;
import android.content.ContentValues;
import android.database.Cursor;
import android.net.Uri;
import android.os.Bundle;

import com.aimline.pro.client.core.PCore;

public final class MDBinderProvider extends ContentProvider {

    @Override
    public Bundle call(String method, String arg, Bundle extras) {
        if ("_VA_|_invoke_".equals(method)) {
            if (PCore.get().isVirtualEngineCallbackEmpty()) {
                PCore.get().setInitBundle(extras);
                return null;
            }
            return PCore.get().getVirtualEngineCallback().invokeFromAnyWhere(extras);
        }
        return null;
    }

    @Override
    public boolean onCreate() {
        return true;
    }

    @Override
    public Cursor query(Uri uri, String[] projection, String selection, String[] selectionArgs, String sortOrder) {
        return null;
    }

    @Override
    public String getType(Uri uri) {
        return null;
    }

    @Override
    public Uri insert(Uri uri, ContentValues values) {
        return null;
    }

    @Override
    public int delete(Uri uri, String selection, String[] selectionArgs) {
        return 0;
    }

    @Override
    public int update(Uri uri, ContentValues values, String selection, String[] selectionArgs) {
        return 0;
    }
}
