package com.hj.assistpro.norecord;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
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
        canvas.drawRect(0, 0, getWidth(), getHeight(), translucentRedPaint);
    }
}
