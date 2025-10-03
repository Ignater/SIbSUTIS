package com.example.lab2

import android.content.ContentValues
import android.content.Context
import android.database.sqlite.SQLiteDatabase
import android.database.sqlite.SQLiteOpenHelper
import android.util.Log
import java.util.*


// Класс для управления базой данных
class MyDatabaseHelper(context: Context) : SQLiteOpenHelper(context, Table.DB_NAME, null, Table.DB_VERSION) {
    override fun onCreate(db: SQLiteDatabase?) {
        db?.execSQL(Table.CREATE_TABLE)
    }

    override fun onUpgrade(db: SQLiteDatabase?, oldVersion: Int, newVersion: Int) {
        db?.execSQL(Table.SQL_DELETE_TABLE)
        onCreate(db)
    }

}
