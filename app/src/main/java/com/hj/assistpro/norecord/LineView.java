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


    public LineView(Context context) {
        super(context);
    }

    @Override
    protected void onDraw(Canvas canvas) {
        super.onDraw(canvas);
        canvas.drawColor(Color.TRANSPARENT, PorterDuff.Mode.CLEAR);
        if (sChetoBall != null && sChetoBall.mBallCount > 0) {
            // 绘制球
            for (int i = 0; i < sChetoBall.mBallCount; i++) {
                ChetoBall.chetoBall ball = sChetoBall.mBalls[i];
                PointF circlePoint = new PointF(0.0f, 0.0f);
                float[] pts = sChetoBall.getBallPtsByIndex(i, circlePoint);
                if (pts != null && !ball.mIsSelected) {
                    int teamType = sChetoBall.getTeamType(i);
                    Paint linePaint = sChetoBall.ballPaints[teamType];
                    Paint circlePaint = sChetoBall.ballCirclePaint[teamType];
                    canvas.drawLines(pts, linePaint);
                    canvas.drawCircle(circlePoint.x, circlePoint.y, (float) ball.mRadius, circlePaint);
                }
            }

            onDrawSelectedBall(canvas);
        }
    }

    private void onDrawSelectedBall(Canvas canvas) {
        for (int i = 0; i < sChetoBall.mBallCount; i++) {
            ChetoBall.chetoBall ball = sChetoBall.mBalls[i];
            if (ball.mIsSelected && ball.mPts.size() >= 1) {
                float x = (float) ball.mPts.get(0).x;
                float y = (float) ball.mPts.get(0).y;
                canvas.drawCircle(x, y, (float) ball.mRadius, sChetoBall.selBallPaint);
                break;// 跳出
            }
        }
    }
}
