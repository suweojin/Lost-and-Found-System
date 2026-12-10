#include <iostream>
using namespace std;

#include "../controller/table_controller.cpp"

class ItemView{
public:
    bool confirmation_prompt(string additionals){
        cout << additionals << endl;

        char choice;
        cout << "Do you wish to proceed (Y/n): ";
        cin >> choice;

        if(cin.fail()){
            cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return false;
        }
        else if(choice=='Y' || choice=='y'){
            return true;
        }
        else{
            return false;
        }
    }

    void print_item_detail(Item item){
        cout << "\nITEM DETAIL:" << endl;

        cout << "\tStatus:\t\t\t";
        if(item.is_claimed){
            cout << "Claimed" << endl;
        } else {
            cout << "Not Claimed" << endl;
        }
        cout << "\tItem Name:\t\t" << item.item_name << endl;
        cout << "\tItem Description:\t" << item.item_description << endl;
        cout << "\tItem Category:\t\t" << item.item_category << endl;
        cout << "\tPlace Found:\t\t" << item.place_found << endl;
        cout << "\tDate Found:\t\t" << item.date_found << endl;
        cout << "\tTime Found:\t\t" << item.time_found << endl << endl;
        cout << "\tClaimer Name:\t\t" << item.claimer_name << endl;
        cout << "\tClaimer Contact:\t" << item.claimer_contact << endl;
        cout << "\tDate Claimed:\t\t" << item.date_claimed << endl;
        cout << endl;
    }

    void print_search_result(ItemModel item_model, string search_value, vector<int> lookup_result, string column_name){
        // SEARCH ITEM FUNCTION VIEW
        cout << "\nSHOWING DATA FROM COLUMN: " << column_name << endl;
        if(lookup_result.size() < 1){
            cout << "Nothing matched: " << search_value << endl;
            return;
        }

        cout << "Showing " << lookup_result.size() << " matched result for: " << search_value << endl;
        for(int i=0; i<lookup_result.size(); i++){
            int item_index = lookup_result[i];
            cout << "\t" << item_index << "." << item_model.item_list[item_index].item_name << endl;
        }

        cout << "\nTo see more of the item\'s detail, use the (3)Expand Item at the main menu and input your selected item\' Item Number." << endl;
    }

    // FUNCTION VIEWS
    void print_main(TableController table_controller){
        cout << "\nLOST AND FOUND SYSTEM" << endl;
        table_controller.print_table();
        cout << "Functions List:" << endl;
        cout << "1.Search Item\t\t2.Item Informations\t\t3.Add Item" << endl;
        cout << "4.Delete Item\t\t5.Update Item\t\t\t6.Show Filtered List" << endl;
        cout << "7.Close Program" << endl;
    }

    int print_update_item(TableController table_controller, vector<Item> item_list){
        bool cancelFlag = false;
        while(!cancelFlag){
            cout << "\nUPDATING ITEM" << endl;
            table_controller.print_table();
            cout << "Type \'-1\' to return to Main Menu." << endl;

            int number;
            cout << "Choose the number of the item that you want to update" << endl;
            cout << "Item Number: ";
            cin >> number;

            if(number==-1){
                cout << "RETURNING TO MENU..." << endl;
                cancelFlag = true;
                break;
            }
            else if(number<0 || number>=item_list.size() || cin.fail()){
                cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }

            return number;
        }
        return -1;
    }

    void print_filtered_list(){

    }
};