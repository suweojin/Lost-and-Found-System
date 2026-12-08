#include <iostream>
#include <string>
using namespace std;

#include "../view/item_view.cpp"

class ItemController{
private:
    void ask_input(string* variable, string question, bool* cancelFlag){
        // get_item_detail() helper function
        string input;
        cout << question << "\nYou: ";
        getline(cin >> ws, input);

        // CHECKS FOR CANCELLATION
        if(input=="q"){
            *cancelFlag = true;
        }
        else{
            *variable = input;
        }
    }

public:
    ItemView item_view;
    ItemModel item_model;

    TableView table_view;
    TableModel table_model;
    TableController table_controller;

    ItemController(ItemView param1, ItemModel param2){
        item_view = param1;
        item_model = param2;
        table_controller.create_table(table_model, table_view);
    }

    void expand_item(){
        int row_number;
        cout << "Input the item number of your selected item to get all information." << endl;
        cout << "Get item detail of item number: ";
        cin >> row_number;

        if(row_number < 0 || row_number >= item_model.item_list.size()){
            cout << "Error: You have inputted an invalid row number     " << endl;
            return;
        }

        item_view.print_item_detail(item_model.item_list[row_number]);
    }

    void get_item_detail(){
        Item new_item;

        bool cancelFlag = false;    
        for(int i=0; i<6; i++){
            cout << endl;
            switch(i){
                case 0:
                    ask_input(&new_item.item_name ,"What is the name of the item?", &cancelFlag);
                    break;
                case 1:
                    ask_input(&new_item.item_description ,"Description of the item?", &cancelFlag);
                    break;
                case 2:
                    // REVISION RECO: Provide user category data from recorded data
                    ask_input(&new_item.item_category ,"Category of the item?", &cancelFlag);
                    break;
                case 3:
                    ask_input(&new_item.place_found ,"Place where the item was found?", &cancelFlag);
                    break;
                case 4:
                    // REVISION RECO: Ask the user in sequence Year->Month->Day, to get more predictable input value
                    ask_input(&new_item.date_found ,"Date when the item was found?", &cancelFlag);
                    break;
                case 5:
                    // Provides the user with predefined choices for time
                    cout << "Type the number of your selected time from the following:" << endl;
                    cout << "1.Morning\n2.Noon\n3.Afternoon\n4.Evening" << endl;

                    char user;
                    cout << "\nTime when the item was found?" << endl;
                    cout << "You: ";
                    cin >> user;

                    string* time_found = &new_item.time_found;
                    switch(user){
                        case '1':
                            *time_found = "Morning";
                            break;
                        case '2':
                            *time_found = "Noon";
                            break;
                        case '3':
                            *time_found = "Afternoon";
                            break;
                        case '4':
                            *time_found = "Evening";
                            break;
                        default:
                            cout << user;
                            cout << "None matches your input, terminating addition of item." << endl;
                            cancelFlag = true;
                            break;
                    };
                    break;
            }
            

            if(cancelFlag){
                return;
            }
        }
        new_item.is_claimed = false;

        item_view.print_item_detail(new_item);      // PRINT THE ITEM DETAIL SUMMARY
        item_model.add_new_item(new_item);          // ADD THIS NEW ITEM TO THE ITEM MODEL
    }

    void delete_item(){
        bool cancelFlag = false;
        while(!cancelFlag){
            table_controller.model.fetch_column_data(item_model);
            table_controller.print_table();

            int row_number;
            cout << "Input \'-1\' to return to main." << endl;
            cout << "\nInput the number of your selected item to delete them." << endl;
            cout << "Delete item with item number: ";
            cin >> row_number;

            if(row_number==-1){
                cout << "RETURNING TO MAIN..." << endl;
                cancelFlag = true;
                break;
            }

            if(row_number >= 0 && row_number < item_model.item_list.size()){
                 bool confirmed = item_view.confirmation_prompt("This will permanently delete the selected item!");
                if(confirmed){
                    item_model.delete_item((int)row_number);
                } else{
                    cout << "Cancelling deletion of selected item." << endl;
                }
                continue;
            }

            cout << "INPUT: " << row_number << endl;
            cout << "Error: You have inputted an invalid row number." << endl;
            cout << "Try Again\n" << endl;
        }
    }

    void search_item(){
        string search_value;
        cout << "Search: ";
        getline(cin >> ws, search_value);

        vector<int> lookup_result = item_model.search_keywords(search_value);
        item_view.print_search_result(item_model, search_value, lookup_result);
    }

    void update_item(){
        int index = item_view.print_update_item(table_controller, item_model.item_list);
        if(index!=-1){
            Item item = item_model.item_list[index];
            bool endFlag = false;
            while(!endFlag){
                item_view.print_item_detail(item);
                cout << "Choose the number of your selected information to update:" << endl;
                cout << "1.Status\n2.Name\n3.Description\n4.Category\n5.Place\n6.Date\n7.Time\n8.Done" << endl;
                item_model.update_item(&item, &endFlag);               
            }
            
            char user;
            cout << "Do you want to save changes? (Y/n): ";
            cin >> user;
            if(user=='Y'||user=='y'){
                item_model.item_list.erase(item_model.item_list.begin() + index);
                item_model.item_list.insert(item_model.item_list.begin() + index, item);
            } else{
                cout << "Discarding changes..." << endl;
            }
        }
    }

    void run(){
        while(true){
            table_controller.model.fetch_column_data(item_model);
            item_view.print_main(table_controller);

            // GET USER INPUT
            char user;
            cout << "\nChoose a number (1-7): ";
            cin >> user;

            switch(user){
                case '1':
                    cout << "\nITEM LOOKUP" << endl;
                    search_item();
                    break;
                
                case '2':
                    cout << "\n<FILTERING LIST>" << endl;
                    break;

                case '3':
                    cout << "\nEXPANDING ITEM" << endl;
                    expand_item();
                    break;

                case '4':
                    cout << "\nADD NEW ITEM" << endl;
                    cout << "Type \"q\" to cancel item adding" << endl;
                    get_item_detail();
                    break;

                case '5':
                    cout << "\nDELETING ITEM" << endl;
                    delete_item();
                    break;

                case '6':
                    update_item();
                    break;

                case '7':
                    cout << "CLOSING PROGRAM..." << endl;
                    return;

                default:
                    cout << "Invalid input. Please select number from 1-7 only." << endl;
                    break;
            }
        }
    }
};