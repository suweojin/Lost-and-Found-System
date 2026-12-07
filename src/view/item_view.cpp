#include <iostream>
using namespace std;

#include "../controller/table_controller.cpp"

class ItemView{
public:
    void print_main(TableController table_controller){
        cout << "\nLOST AND FOUND SYSTEM" << endl;
        table_controller.print_table();
        cout << "Functions List:" << endl;
        cout << "1.Search Keyword\t2.Filter List\t\t3.Expand Item" << endl;
        cout << "4.Add New Item\t\t5.Exit Program" << endl;
    }

    void print_item_detail(Item item){
        cout << "\nITEM DETAIL:" << endl;
        cout << "\tItem Name:\t\t" << item.item_name << endl;
        cout << "\tItem Description:\t" << item.item_description << endl;
        cout << "\tItem Category:\t\t" << item.item_category << endl;
        cout << "\tPlace Found:\t\t" << item.place_found << endl;
        cout << "\tDate Found:\t\t" << item.date_found << endl;
        cout << "\tTime Found:\t\t" << item.time_found << endl;
        cout << endl;
    }
};