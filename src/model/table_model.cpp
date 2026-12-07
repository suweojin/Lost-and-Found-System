#include <iostream>
#include <string>
#include <vector>
using namespace std;

#include "item_model.cpp"

typedef struct {
    string title;
    vector<string> rows;
} Column;

enum Column_Data{
    TITLE, ROWS
};

class TableModel{
public:
    int width, height;
    vector<Column> columns;

    void add_row(Item item){
        columns[0].rows.push_back(item.item_name);        // column.name
        columns[1].rows.push_back(item.item_category);    // column.category
        columns[2].rows.push_back(item.date_found);        // column.date
        columns[3].rows.push_back(item.time_found);        // column.time
        height += 1;
    }

    void clear_table(){
        columns[0].rows.clear();     // column.name
        columns[1].rows.clear();     // column.category
        columns[2].rows.clear();     // column.date
        columns[3].rows.clear();     // column.time
        height = 4;
    }

    void fetch_column_data(ItemModel item_model){
        // CLEAR THE ROW FIRST. (BETTER is to compare both array and only append the newly added item)
        clear_table();
        
        for(int i=0; i<item_model.item_list.size(); i++){
            Item current_item = item_model.item_list[i];
            
            // Populate the column's row after clearing them
            add_row(current_item);
        }
    }
};