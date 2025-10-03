package com.example.lab2

import android.provider.BaseColumns

object Table : BaseColumns {
    const val TABLE_NAME = "students"
    const val COLUMN_NAME = "name"
    const val COLUMN_WEIGHT = "weight"
    const val COLUMN_GROWTH = "growth"
    const val COLUMN_AGE = "age"

    const val DB_VERSION = 1
    const val DB_NAME = "Students.db"

    const val CREATE_TABLE = "CREATE TABLE IF NOT EXISTS $TABLE_NAME (" +
            "${BaseColumns._ID} INTEGER PRIMARY KEY, $COLUMN_NAME TEXT, $COLUMN_WEIGHT REAL, $COLUMN_GROWTH REAL, $COLUMN_AGE INTEGER)"

    const val SQL_DELETE_TABLE = "DROP TABLE IF EXISTS $TABLE_NAME"
}