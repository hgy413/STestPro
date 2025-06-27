package com.hj.assistpro.norecord;

import static com.hj.assistpro.norecord.LineFragment.sChetoBall;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.PointF;
import android.graphics.PorterDuff;
import android.view.View;

public class LineView extends View {

    // 在类中声明
    private final Paint translucentRedPaint = new Paint();

    public LineView(Context context) {
        super(context);
        translucentRedPaint.setColor(Color.argb(128, 255, 0, 0)); // 半透明红色
        translucentRedPaint.setStyle(Paint.Style.FILL);

    }

    @Override
    protected void onDraw(Canvas canvas) {
        super.onDraw(canvas);
        canvas.drawColor(Color.TRANSPARENT, PorterDuff.Mode.CLEAR);
       // canvas.drawRect(0, 0, getWidth(), getHeight(), translucentRedPaint);
        if (sChetoBall != null && sChetoBall.mBallCount > 0) {
            // 绘制球
            for (int i = 0; i < sChetoBall.mBallCount/2 + 1; i++) {
                ChetoBall.chetoBall ball = sChetoBall.mBalls[i];
                if (ball != null && ball.mPts != null && !ball.mPts.isEmpty()) {
                    // 获取第一个点的坐标
                    ChetoBall.chetoPoint firstPoint = ball.mPts.get(0);
                    if (firstPoint != null) {
                        float centerX = (float) firstPoint.x;
                        float centerY = (float) firstPoint.y;
                        float radius = (float) ball.mRadius;
                        
                        // 用半透明红色画圆
                        canvas.drawCircle(centerX, centerY, radius, translucentRedPaint);
                    }
                }
            }
        }
    }
}
