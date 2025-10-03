package com.example.zaikin.grishaev.db

import android.content.ContentValues
import android.content.Context
import android.database.Cursor
import android.database.sqlite.SQLiteDatabase
import android.database.sqlite.SQLiteOpenHelper
import android.util.Log
import kotlin.random.Random

class DataBase(context: Context) : SQLiteOpenHelper(context, DATABASE_NAME, null, DATABASE_VERSION) {

    companion object {
        private const val DATABASE_NAME = "Students.db"
        private const val DATABASE_VERSION = 1
        private const val TABLE_NAME = "students_table"
        private const val COLUMN_ID = "_id"
        private const val COLUMN_NAME = "NAME"
        private const val COLUMN_WEIGHT = "WEIGHT"
        private const val COLUMN_HEIGHT = "HEIGHT"
        private const val COLUMN_AGE = "AGE"
    }

    override fun onCreate(db: SQLiteDatabase) {
        val query = "CREATE TABLE $TABLE_NAME ($COLUMN_ID INTEGER PRIMARY KEY AUTOINCREMENT, " +
                "$COLUMN_NAME TEXT, $COLUMN_WEIGHT REAL, $COLUMN_HEIGHT REAL, $COLUMN_AGE INTEGER);" //SQL-запрос на создание таблицы, в которой определены столбцы с их типами данных и свойствами
        Log.i("QUERY", query)
        db.execSQL(query)
    }

    override fun onUpgrade(db: SQLiteDatabase, oldVersion: Int, newVersion: Int) {
        db.execSQL("DROP TABLE IF EXISTS $TABLE_NAME")
        onCreate(db)
    }

    fun addStudent() {
        val db = this.writableDatabase
        val cv = ContentValues()
        cv.put(COLUMN_NAME, getRandomName())
        cv.put(COLUMN_WEIGHT, Random.nextInt(40, 100).toDouble())
        cv.put(COLUMN_HEIGHT, Random.nextInt(160, 200).toDouble())
        cv.put(COLUMN_AGE, Random.nextInt(18, 30))
        db.insert(TABLE_NAME, null, cv)
    }

    fun deleteAllData() {
        val db = writableDatabase
        db.delete(TABLE_NAME, null, null)
        db.execSQL("DELETE FROM SQLITE_SEQUENCE WHERE NAME = '$TABLE_NAME'")
        db.close()
    }

    fun sortByAge(): Cursor {
        val db = readableDatabase
        return db.rawQuery("SELECT * FROM $TABLE_NAME ORDER BY $COLUMN_AGE", null)
    }

//    fun sortByAgeDescending(): Cursor {
//        val db = readableDatabase
//        return db.rawQuery("SELECT * FROM $TABLE_NAME ORDER BY $COLUMN_AGE DESC", null)
//    }

    fun getRandomName(): String {
        val names = listOf(
            "Александр", "Анастасия", "Наталья", "Дарья", "Нелли", "Михаил", "Игнат", "Игнатий", "София", "Владимир",
            "Владислав", "Вадим", "Денис", "Кирилл", "Ольга", "Алёна", "Анна", "Елена", "Ян", "Данил",
            "Яна", "Максим", "Егор", "Святослав", "Елизавета", "Олег", "Алан", "Илья", "Ксения", "Никита"
        )
        return names.random()
    }

}