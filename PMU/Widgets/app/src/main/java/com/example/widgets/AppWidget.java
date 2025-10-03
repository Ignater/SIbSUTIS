package com.example.widgets;

import android.app.PendingIntent;
import android.appwidget.AppWidgetManager;
import android.appwidget.AppWidgetProvider;
import android.content.Context;
import android.content.Intent;
import android.widget.RemoteViews;

import retrofit2.Call;
import retrofit2.Callback;
import retrofit2.Response;
import retrofit2.Retrofit;
import retrofit2.converter.gson.GsonConverterFactory;
import retrofit2.http.GET;
import retrofit2.http.Query;

/**
 * Implementation of App Widget functionality.
 */
public class AppWidget extends AppWidgetProvider {

    interface RequestCrypto{
        @GET("/api/v3/ticker/price")
        Call<CryptoData> getCrypto(@Query("symbol") String symbol);
    }
    static void updateAppWidget(Context context, AppWidgetManager appWidgetManager,
                                int appWidgetId) {

        String widgetText = "";

        // Construct the RemoteViews object
        RemoteViews views = new RemoteViews(context.getPackageName(), R.layout.app_widget);

        Intent intent = new Intent(context, MainActivity.class);
        PendingIntent pendingIntent = PendingIntent.getActivity(context,
                0, intent, PendingIntent.FLAG_IMMUTABLE);
        views.setOnClickPendingIntent(R.id.appwidget_text, pendingIntent);
        appWidgetManager.updateAppWidget(appWidgetId, views);

        Retrofit retrofit = new Retrofit.Builder()
                .baseUrl("https://www.binance.com")
                .addConverterFactory(GsonConverterFactory.create())
                .build();
        RequestCrypto requestCrypto = retrofit.create(RequestCrypto.class);

            requestCrypto.getCrypto("SOLUSDT").enqueue(
                    new Callback<CryptoData>() {
                        @Override
                        public void onResponse(Call<CryptoData> call, Response<CryptoData> response) {
                            CryptoData data = response.body();
                            views.setTextViewText(R.id.appwidget_text, "SOLUSDT: " + data.getPrice()+" $");
                            appWidgetManager.updateAppWidget(appWidgetId, views);
                        }
                        @Override
                        public void onFailure(Call<CryptoData> call, Throwable t) {
                            views.setTextViewText(R.id.appwidget_text, t.getMessage());
                            appWidgetManager.updateAppWidget(appWidgetId, views);
                        }
                    }
            );

        // Instruct the widget manager to update the widget
        appWidgetManager.updateAppWidget(appWidgetId, views);
    }

    @Override
    public void onUpdate(Context context, AppWidgetManager appWidgetManager, int[] appWidgetIds) {
        // There may be multiple widgets active, so update all of them
        for (int appWidgetId : appWidgetIds) {
            updateAppWidget(context, appWidgetManager, appWidgetId);
        }
    }

    @Override
    public void onEnabled(Context context) {
        // Enter relevant functionality for when the first widget is created
    }

    @Override
    public void onDisabled(Context context) {
        // Enter relevant functionality for when the last widget is disabled
    }
}