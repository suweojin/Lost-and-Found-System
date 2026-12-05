#include <iostream>
#include <string>
#include <vector>
using namespace std;

#include "../view/table_view.cpp"

typedef struct{
    string item_name, item_description, item_category, place_found, date_found, time_found;
} Item;

class ItemModel{
private:
    vector<Item> item_list;

public:
    // REFACTOR THIS LATER (Table Functions)!!!
    void fetch_column_data(Table* table){
        // CLEAR THE ROW FIRST. (BETTER is to compare both array and only append the newly added item)
        table->columns[0].rows.clear();     // column.name
        table->columns[1].rows.clear();     // column.category
        table->columns[2].rows.clear();     // column.date
        table->columns[3].rows.clear();     // column.time
        table->height = 4;
        for(int i=0; i<item_list.size(); i++){
            Item current_item = item_list[i];
            
            // Populate the column's row after clearing them
            table->columns[0].rows.push_back(current_item.item_name);        // column.name
            table->columns[1].rows.push_back(current_item.item_category);    // column.category
            table->columns[2].rows.push_back(current_item.date_found);        // column.date
            table->columns[3].rows.push_back(current_item.time_found);        // column.time
            table->height += 1;
        }
    }

    void add_new_item(Item new_item){
        string name, description, category, place, date, time;
        name = new_item.item_name;
        description = new_item.item_description;
        category = new_item.item_category;
        place = new_item.place_found;
        date = new_item.date_found;
        time = new_item.time_found;

        if(name!="" && description!="" && category!="" &&
        place!="" && date!="" && time!=""){
            item_list.push_back(new_item);
            cout << "Successfully added a new item!\nNew Count: " << item_list.size() << endl;
        }
    }
};