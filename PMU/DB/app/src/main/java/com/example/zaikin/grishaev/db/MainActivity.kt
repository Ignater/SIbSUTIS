package com.example.zaikin.grishaev.db

import android.database.Cursor
import android.os.Bundle
import android.util.TypedValue
import android.widget.TableLayout
import android.widget.TableRow
import android.widget.TextView
import androidx.appcompat.app.AppCompatActivity

class MainActivity : AppCompatActivity() {
    var dataBase: DataBase? = null
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContentView(R.layout.activity_main)
        val tableLayout = findViewById<TableLayout>(R.id.tableLayout)

        dataBase = DataBase(this)
        dataBase?.deleteAllData()

        createStudents()
        displayData(tableLayout)
    }

    private fun createStudents() {
        repeat(50) {
            dataBase?.addStudent()
        }
    }

    private fun displayData(tableLayout: TableLayout) {
        val size = 13
        val cursor: Cursor? = dataBase?.sortByAge()
        while (cursor?.moveToNext() == true) {
            val row = TableRow(this)
            row.addView(addData(cursor.getInt(0).toString(), size))
            row.addView(addData(cursor.getString(1).toString(), size))
            row.addView(addData(cursor.getString(2).toString(), size))
            row.addView(addData(cursor.getString(3).toString(), size))
            row.addView(addData(cursor.getString(4).toString(), size))
            tableLayout.addView(row)
        }
    }

    private fun addData(field: String, size: Int): TextView {
        val data = TextView(this)
        data.text = field
        data.setPadding(10, 10, 10, 10)
        data.setTextSize(TypedValue.COMPLEX_UNIT_SP, size.toFloat())
        return data
    }
}