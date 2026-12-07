#include "controller/table_controller.cpp"

int main(){
    TableModel table_model;
    TableView table_view;
    TableController table_controller = TableController(table_model, table_view);

    return 0;
}