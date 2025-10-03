package com.example.lab2

import android.annotation.SuppressLint
import android.content.ContentValues
import android.content.Context
import android.database.sqlite.SQLiteDatabase

class MyDatabaseManager(val context: Context) {
    val myDatabaseHelper = MyDatabaseHelper(context)
    var db: SQLiteDatabase? = null

    fun openDb() {
        db = myDatabaseHelper.writableDatabase
    }

    fun insertToDatabase(name: String, weight: Double, growth: Double, age: Int) {
        val values = ContentValues().apply {
            put(Table.COLUMN_NAME, name)
            put(Table.COLUMN_WEIGHT, weight)
            put(Table.COLUMN_GROWTH, growth)
            put(Table.COLUMN_AGE, age)
        }
        db?.insert(Table.TABLE_NAME, null, values)
    }

    @SuppressLint("Range")
    fun readDatabaseData(): ArrayList<String> {
        val nameList = ArrayList<String>()
        val cursor = db?.query(Table.TABLE_NAME, null, null, null, null, null, null)

        with(cursor){
            while (cursor?.moveToNext()!!){
                val nameText = cursor.getString(cursor.getColumnIndex(Table.COLUMN_NAME))
                nameList.add(nameText.toString())
            }
        }
        cursor?.close()
        return nameList
    }

    fun closeDatabase() {
        myDatabaseHelper.close()
    }
}