package com.example.widgets;

import android.os.Bundle;
import android.view.View;
import android.widget.Button;
import android.widget.TextView;

import androidx.activity.EdgeToEdge;
import androidx.appcompat.app.AppCompatActivity;
import androidx.core.graphics.Insets;
import androidx.core.view.ViewCompat;
import androidx.core.view.WindowInsetsCompat;

import java.lang.reflect.Array;
import java.util.List;

import retrofit2.Call;
import retrofit2.Callback;
import retrofit2.Response;
import retrofit2.Retrofit;
import retrofit2.converter.gson.GsonConverterFactory;
import retrofit2.http.GET;
import retrofit2.http.Path;
import retrofit2.http.Query;

class MyPair{
    TextView view;
    String symbol;
    public MyPair(TextView view, String symbol){
        this.view=view;
        this.symbol=symbol;
    }
}

public class MainActivity extends AppCompatActivity {

    void updateInterface(){

        TextView btc = findViewById(R.id.btc);
        TextView eth = findViewById(R.id.eth);
        TextView sol = findViewById(R.id.sol);
        TextView ltc = findViewById(R.id.ltc);


        Retrofit retrofit = new Retrofit.Builder()
                .baseUrl("https://www.binance.com")
                .addConverterFactory(GsonConverterFactory.create())
                .build();
        RequestCrypto requestCrypto = retrofit.create(RequestCrypto.class);

        MyPair[] symbols = {
                new MyPair(btc, "BTCUSDT"),
                new MyPair(eth, "ETHUSDT"),
                new MyPair(sol, "SOLUSDT"),
                new MyPair(ltc, "LTCUSDT")
        };

        for(MyPair pair : symbols){
            requestCrypto.getCrypto(pair.symbol).enqueue(
                    new Callback<CryptoData>() {
                        @Override
                        public void onResponse(Call<CryptoData> call, Response<CryptoData> response) {
                            CryptoData data = response.body();
                            pair.view.setText(data.getPrice()+" $");
                        }

                        @Override
                        public void onFailure(Call<CryptoData> call, Throwable t) {
                            pair.view.setText(t.getMessage());
                        }
                    }
            );
        }

    }


    interface RequestCrypto{
        @GET("/api/v3/ticker/price")
        Call<CryptoData> getCrypto(@Query("symbol") String symbol);
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        EdgeToEdge.enable(this);
        setContentView(R.layout.activity_main);
        ViewCompat.setOnApplyWindowInsetsListener(findViewById(R.id.main), (v, insets) -> {
            Insets systemBars = insets.getInsets(WindowInsetsCompat.Type.systemBars());
            v.setPadding(systemBars.left, systemBars.top, systemBars.right, systemBars.bottom);
            return insets;
        });

        Button update = (Button)findViewById(R.id.button);
        updateInterface();
        update.setOnClickListener(
                new View.OnClickListener() {
                    @Override
                    public void onClick(View v) {
                        updateInterface();
                    }
                }
        );




    }
}