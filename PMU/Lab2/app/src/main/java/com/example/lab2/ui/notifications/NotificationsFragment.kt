package com.example.lab2.ui.notifications

import android.R
import android.graphics.Typeface
import android.os.Bundle
import android.util.TypedValue
import android.view.Gravity
import android.view.LayoutInflater
import android.view.View
import android.view.ViewGroup
import android.widget.ImageView
import android.widget.TableLayout
import android.widget.TableRow
import android.widget.TextView
import androidx.fragment.app.Fragment


class NotificationsFragment : Fragment() {
    //private val myDatabaseManager = MyDatabaseManager(this.requireContext())
    override fun onCreateView(
        inflater: LayoutInflater,
        container: ViewGroup?,
        savedInstanceState: Bundle?
    ): View {

        val view = inflater.inflate(com.example.lab2.R.layout.fragment_notifications, container, false)

        val table = TableLayout(this.requireContext())

        table.isStretchAllColumns = true
        table.isShrinkAllColumns = true

        val rowTitle = TableRow(this.requireContext())
        rowTitle.gravity = Gravity.CENTER_HORIZONTAL

        val rowDayLabels = TableRow(this.requireContext())
        val rowHighs = TableRow(this.requireContext())
        val rowLows = TableRow(this.requireContext())
        val rowConditions = TableRow(this.requireContext())
        rowConditions.gravity = Gravity.CENTER

        val empty = TextView(this.requireContext())

        // title column/row

        // title column/row
        val title = TextView(this.requireContext())
        title.text = "Weather Table"

        title.setTextSize(TypedValue.COMPLEX_UNIT_DIP, 18f)
        title.gravity = Gravity.CENTER
        title.setTypeface(Typeface.SERIF, Typeface.BOLD)

        val params = TableRow.LayoutParams()
        params.span = 6

        rowTitle.addView(title, params)

        // labels column

        // labels column
        val highsLabel = TextView(this.requireContext())
        highsLabel.text = "Day High"
        highsLabel.setTypeface(Typeface.DEFAULT_BOLD)

        val lowsLabel = TextView(this.requireContext())
        lowsLabel.text = "Day Low"
        lowsLabel.setTypeface(Typeface.DEFAULT_BOLD)

        val conditionsLabel = TextView(this.requireContext())
        conditionsLabel.text = "Conditions"
        conditionsLabel.setTypeface(Typeface.DEFAULT_BOLD)

        rowDayLabels.addView(empty)
        rowHighs.addView(highsLabel)
        rowLows.addView(lowsLabel)
        rowConditions.addView(conditionsLabel)

        // day 1 column

        // day 1 column
        val day1Label = TextView(this.requireContext())
        day1Label.text = "Mar 7"
        day1Label.setTypeface(Typeface.SERIF, Typeface.BOLD)

        val day1High = TextView(this.requireContext())
        day1High.text = "28°C"
        day1High.gravity = Gravity.CENTER_HORIZONTAL

        val day1Low = TextView(this.requireContext())
        day1Low.text = "15°C"
        day1Low.gravity = Gravity.CENTER_HORIZONTAL

        val day1Conditions = ImageView(this.requireContext())
        day1Conditions.setImageResource(R.drawable.ic_menu_week)

        rowDayLabels.addView(day1Label)
        rowHighs.addView(day1High)
        rowLows.addView(day1Low)
        rowConditions.addView(day1Conditions)

        // day2 column

        // day2 column
        val day2Label = TextView(this.requireContext())
        day2Label.text = "Mar 8"
        day2Label.setTypeface(Typeface.SERIF, Typeface.BOLD)

        val day2High = TextView(this.requireContext())
        day2High.text = "26°C"
        day2High.gravity = Gravity.CENTER_HORIZONTAL

        val day2Low = TextView(this.requireContext())
        day2Low.text = "14°C"
        day2Low.gravity = Gravity.CENTER_HORIZONTAL

        val day2Conditions = ImageView(this.requireContext())
        day2Conditions.setImageResource(R.drawable.ic_menu_day)

        rowDayLabels.addView(day2Label)
        rowHighs.addView(day2High)
        rowLows.addView(day2Low)
        rowConditions.addView(day2Conditions)

        // day3 column

        // day3 column
        val day3Label = TextView(this.requireContext())
        day3Label.text = "Mar 9"
        day3Label.setTypeface(Typeface.SERIF, Typeface.BOLD)

        val day3High = TextView(this.requireContext())
        day3High.text = "23°C"
        day3High.gravity = Gravity.CENTER_HORIZONTAL

        val day3Low = TextView(this.requireContext())
        day3Low.text = "3°C"
        day3Low.gravity = Gravity.CENTER_HORIZONTAL

        val day3Conditions = ImageView(this.requireContext())
        day3Conditions.setImageResource(R.drawable.ic_menu_month)

        rowDayLabels.addView(day3Label)
        rowHighs.addView(day3High)
        rowLows.addView(day3Low)
        rowConditions.addView(day3Conditions)

        // day4 column

        // day4 column
        val day4Label = TextView(this.requireContext())
        day4Label.text = "Mar 10"
        day4Label.setTypeface(Typeface.SERIF, Typeface.BOLD)

        val day4High = TextView(this.requireContext())
        day4High.text = "17°C"
        day4High.gravity = Gravity.CENTER_HORIZONTAL

        val day4Low = TextView(this.requireContext())
        day4Low.text = "5°C"
        day4Low.gravity = Gravity.CENTER_HORIZONTAL

        val day4Conditions = ImageView(this.requireContext())
        day4Conditions.setImageResource(R.drawable.ic_menu_today)

        rowDayLabels.addView(day4Label)
        rowHighs.addView(day4High)
        rowLows.addView(day4Low)
        rowConditions.addView(day4Conditions)

        // day5 column

        // day5 column
        val day5Label = TextView(this.requireContext())
        day5Label.text = "Mar 11"
        day5Label.setTypeface(Typeface.SERIF, Typeface.BOLD)

        val day5High = TextView(this.requireContext())
        day5High.text = "19°C"
        day5High.gravity = Gravity.CENTER_HORIZONTAL

        val day5Low = TextView(this.requireContext())
        day5Low.text = "6°C"
        day5Low.gravity = Gravity.CENTER_HORIZONTAL

        val day5Conditions = ImageView(this.requireContext())
        day5Conditions.setImageResource(R.drawable.ic_menu_my_calendar)

        rowDayLabels.addView(day5Label)
        rowHighs.addView(day5High)
        rowLows.addView(day5Low)
        rowConditions.addView(day5Conditions)

        table.addView(rowTitle)
        table.addView(rowDayLabels)
        table.addView(rowHighs)
        table.addView(rowLows)
        table.addView(rowConditions)

        //setContentView(table)

        return table
    }
}