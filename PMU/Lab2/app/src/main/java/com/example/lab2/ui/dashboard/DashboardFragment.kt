package com.example.lab2.ui.dashboard

import android.os.Bundle
import android.view.LayoutInflater
import android.view.View
import android.view.ViewGroup
import android.widget.ArrayAdapter
import android.widget.ListView
import android.widget.Toast
import androidx.fragment.app.Fragment


class DashboardFragment : Fragment() {
    override fun onCreateView(
        inflater: LayoutInflater, container: ViewGroup?,
        savedInstanceState: Bundle?
    ): View {
        val view: View = inflater.inflate(com.example.lab2.R.layout.fragment_dashboard, container, false)
//        val listName = resources.getStringArray(com.example.lab2.R.array.cat_names)
//        val arrayAdapter: ArrayAdapter<String> = ArrayAdapter(this.requireContext(),android.R.layout.simple_list_item_1,listName)
//        var listView = view.findViewById<ListView>(com.example.lab2.R.id.listView)
//        listView.adapter = arrayAdapter


        val listView = ListView(this.requireContext())

        val listName = resources.getStringArray(com.example.lab2.R.array.goods)

        val adapter = ArrayAdapter(this.requireContext(), android.R.layout.simple_list_item_1, listName)

        listView.adapter = adapter

        val params = ViewGroup.LayoutParams(
            ViewGroup.LayoutParams.MATCH_PARENT,
            ViewGroup.LayoutParams.MATCH_PARENT
        )

        listView.layoutParams = params

        return listView
    }

}