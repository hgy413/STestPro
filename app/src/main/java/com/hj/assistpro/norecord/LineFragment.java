package com.hj.assistpro.norecord;

import android.app.Activity;
import android.app.Fragment;
import android.content.Context;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.view.LayoutInflater;
import android.view.View;
import android.view.ViewGroup;
import android.view.ViewTreeObserver;
import android.widget.ImageView;
import android.widget.RelativeLayout;

import com.aimline.pro.helper.utils.VLog;
import google.gson.internal.host.HostContextThemeWrapper;
import google.gson.internal.host.HostResource;

import com.aimline.pro.norecord.BallDataNative;
import com.engine.d.AutoPlayHelper;
import com.hj.assistpro.R;
import com.hj.assistpro.utils.CustomUtils;

public class LineFragment extends Fragment {
    private static final String TAG = "LineFragment";
    public LineView mLineView;
    public ImageView mAutoPlayView;

    private View mView;
    private int mScreenWidth;
    private int mScreenHeight;

    public Handler mHandler;
    private boolean isRefreshing = false;
    private int refreshCount = 0;
    private static final int MAX_REFRESH_ERRORS = 10;

    private final ViewTreeObserver.OnGlobalLayoutListener mOnGlobalLayoutListener = new ViewTreeObserver.OnGlobalLayoutListener() {
        @Override
        public void onGlobalLayout() {
            Context context = getContext();
            if (context instanceof Activity) {
                View decorView = ((Activity) context).getWindow().getDecorView();
                if (decorView.getWidth() != mScreenWidth || decorView.getHeight() != mScreenHeight) {
                    mScreenWidth = decorView.getWidth();
                    mScreenHeight = decorView.getHeight();
                    initView();
                }
            }
        }
    };


    @Override
    public View onCreateView(LayoutInflater inflater, ViewGroup container, Bundle savedInstanceState) {
        LayoutInflater inflater2 = inflater.cloneInContext(new HostContextThemeWrapper());
        return inflater2.inflate(R.layout.guide, container, false);
    }

    @Override
    public void onViewCreated(View view, Bundle savedInstanceState) {
        super.onViewCreated(view, savedInstanceState);
        mView = view;
        mHandler = new Handler(Looper.myLooper());

        getActivityWidthAndHeight();
    }

    private void getActivityWidthAndHeight() {
        Activity activity = getActivity();
        if (activity == null) {
            return;
        }

        final View decorView = activity.getWindow().getDecorView();
        ViewTreeObserver observer = decorView.getViewTreeObserver();
        observer.addOnGlobalLayoutListener(mOnGlobalLayoutListener);
    }

    private void initView() {
        mHandler.post(() -> {
            try {
                if (mLineView == null) {
                    mLineView = new LineView(getActivity());
                    ViewGroup.LayoutParams layoutParams = new ViewGroup.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT);
                    ((ViewGroup) mView).addView(mLineView, 0, layoutParams);
                }

                if (mAutoPlayView == null) {
                    mAutoPlayView = new ImageView(getActivity());
                    RelativeLayout.LayoutParams rlLayout = new RelativeLayout.LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT, ViewGroup.LayoutParams.WRAP_CONTENT);
                    rlLayout.addRule(RelativeLayout.ALIGN_PARENT_TOP);
                    rlLayout.addRule(RelativeLayout.CENTER_HORIZONTAL);
                    rlLayout.topMargin = CustomUtils.dip2px(getActivity(), 20);
                    mAutoPlayView.setLayoutParams(rlLayout);
                    mAutoPlayView.setImageDrawable(HostResource.get().getDrawable(R.drawable.auto_pause));
                    mAutoPlayView.setScaleType(ImageView.ScaleType.FIT_XY);
                    ((ViewGroup) mView).addView(mAutoPlayView, 1);
                    mAutoPlayView.setAlpha(0xd0);
                    mAutoPlayView.setOnClickListener(view -> handleAutoPlay());

                    refreshLine(); // 初始化控件后开始刷新线条数据
                }
            } catch (Exception e) {
                VLog.e(TAG, "Error initializing LineView", e);
            }
        });
    }

    private void refreshLine() {
        if (isRefreshing) {
            return;
        }

        isRefreshing = true;
        
        try {
            // 检查屏幕尺寸是否有效
            if (mScreenWidth <= 0 || mScreenHeight <= 0) {
                VLog.e(TAG, "Invalid screen dimensions: " + mScreenWidth + "x" + mScreenHeight);
                return;
            }

            String json = BallDataNative.getUnuseData(mScreenWidth, mScreenHeight);
            if (mLineView != null) {
                mLineView.invalidate();
            }
            
            // 重置错误计数
            refreshCount = 0;
            
        } catch (UnsatisfiedLinkError e) {
            VLog.e(TAG, "JNI method not found or library not loaded", e);
            refreshCount++;
            if (refreshCount > MAX_REFRESH_ERRORS) {
                VLog.e(TAG, "Too many JNI errors, stopping refresh");
                return;
            }
        } catch (Exception e) {
            VLog.e(TAG, "Error in refreshLine", e);
            refreshCount++;
            if (refreshCount > MAX_REFRESH_ERRORS) {
                VLog.e(TAG, "Too many refresh errors, stopping refresh");
                return;
            }
        } finally {
            isRefreshing = false;
        }

        // 延迟下次刷新，增加到30ms以减少调用频率
        mHandler.postDelayed(() -> {
            if (refreshCount <= MAX_REFRESH_ERRORS) {
                refreshLine();
            }
        }, 30);
    }

    private void handleAutoPlay() {
        AutoPlayHelper.mIsAutoPlay = !AutoPlayHelper.mIsAutoPlay;
        reflashAutoPlayDrawable();
    }

    private void reflashAutoPlayDrawable() {
        if (AutoPlayHelper.mIsAutoPlay) {
            mAutoPlayView.setImageDrawable(HostResource.get().getDrawable(R.drawable.auto_play));
        } else {
            mAutoPlayView.setImageDrawable(HostResource.get().getDrawable(R.drawable.auto_pause));
        }
    }
}
