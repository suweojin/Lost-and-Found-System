#include "../view/table_view.cpp"

class TableController{
public:
    TableModel model;
    TableView view;

    void create_table(TableModel param1, TableView param2){
        // Initialized Table Controller
        model = param1;
        view = param2;

        // Initialized Table View
        model.width = 120;
        model.height = 4;

        // INITIALIZE COLUMNS
        Column item_name;
        Column item_category;
        Column item_date_found;
        Column item_time_found;

        // INITIALIZE COLUMN DETAILS
        item_name.title = "Name";
        item_category.title = "Category";
        item_date_found.title = "Date Found";
        item_time_found.title = "Claim Status";

        model.columns.push_back(item_name); 
        model.columns.push_back(item_category); 
        model.columns.push_back(item_date_found); 
        model.columns.push_back(item_time_found); 
    }

    void print_table(){
        view.print_table(model);
    }
};