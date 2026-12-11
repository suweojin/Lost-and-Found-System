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

    void see_item_detail(){
        int row_number;
        cout << "\nITEM INFORMATION" << endl;
        cout << "Input the item number of your selected item to get all information." << endl;
        cout << "Get item detail of item number: ";
        cin >> row_number;

        if(row_number < 0 || row_number >= item_model.item_list.size()){
            cout << "Error: You have inputted an invalid row number     " << endl;
            cin.clear();
            return;
        }

        item_view.print_item_detail(item_model.item_list[row_number]);
    }

    void add_item(){
        Item new_item;

        cout << "\nADD NEW ITEM" << endl;
        cout << "Type \"q\" to cancel item adding" << endl;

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

                case 4: {
                    // ASK USER TO INPUT DATE IN SEQUENCE (DD -> MM -> YYYY)
                    cout << "Date when the item was found?" << endl;
                    string date_found = input_date();
                    new_item.date_found = date_found;
                    break;
                }

                case 5:
                    // ASK USER TO CHOOSE FROM THE PREDEFINED TIME VALUES
                    cout << "Time when the item was found?" << endl;
                    string time = input_time();
                    if(time==""){
                        cancelFlag = true;
                    } else{
                        new_item.time_found = time;
                    }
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
            item_model.sync_database();
            table_controller.model.fetch_column_data(item_model);
            cout << "\nDELETING ITEM" << endl;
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
            else if(row_number<0 || row_number >= item_model.item_list.size() || cin.fail()){
                cout << "INPUT: " << row_number << endl;
                cout << "Error: You have inputted an invalid row number." << endl;
                cout << "Try Again\n" << endl;
                cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }

            bool confirmed = item_view.confirmation_prompt("This will permanently delete the selected item!");
            if(confirmed){
                item_model.delete_item((int)row_number);
            } else{
                cout << "Cancelling deletion of selected item." << endl;
            }
        }
    }

    void search_item(){
        cout << "\nITEM LOOKUP" << endl;

        string search_value;
        cout << "Search: ";
        getline(cin >> ws, search_value);

        vector<int> lookup_result = item_model.search_keywords(search_value);
        item_view.print_search_result(item_model, search_value, lookup_result, "Name");
    }

    void update_item(){
        int index = item_view.print_update_item(table_controller, item_model.item_list);
        if(index!=-1){
            Item item = item_model.item_list[index];
            bool endFlag = false;
            while(!endFlag){
                item_view.print_item_detail(item);
                cout << "Choose the number of your selected information to update:" << endl;
                cout << "1.Status\n2.Name\n3.Description\n4.Category\n5.Place\n6.Date\n7.Time\n8.Claim Item\n0.Done" << endl;
                item_model.update_item(&item, &endFlag);               
            }
            
            char user;
            item_view.print_item_detail(item);
            cout << "\nDo you want to save changes? (Y/n): ";
            cin >> user;
            if(user=='Y'||user=='y'){
                item_model.item_db.update_item(item);
            } else{
                cout << "Discarding changes..." << endl;
            }
        }
    }

    void filter_item(){
        cout << "\nFILTERED LIST" << endl;

        bool cancelFlag = false;
        while(!cancelFlag){
            int col;
            cout << "Select the column you want to print filtered list:" << endl;
            cout << "1.Category\n2.Place\n3.Date\n4.Time\n5.Status\n0.Back" << endl;
            cout << "\nYou: ";
            cin >> col;

            string column_name;
            switch(col){
                case 0:
                    cancelFlag = true;
                    return;
                case 1:
                    cout << "Filtering: Category" << endl;
                    column_name = "Category";
                    break;
                case 2:
                    cout << "Filtering: Place" << endl;
                    column_name = "Place Found";
                    break;
                case 3:
                    cout << "Filtering: Date" << endl;
                    column_name = "Date Found";
                    break;
                case 4:
                    cout << "Filtering: Time" << endl;
                    column_name = "Time Found";
                    break;
                case 5:
                    cout << "Filtering: Status" << endl;
                    column_name = "Status";
                    break;
                default:
                    cout << "Error: Invalid input, try again..." << endl;
                    continue;
            }

            vector<string> column_data = item_model.get_column_rows(col);
            if (!column_data.empty()) {
                // REMOVES ANY DUPLICATED DATA
                vector<string> unique;
                for (const string& f : column_data) {
                    if (find(unique.begin(), unique.end(), f) == unique.end()) {
                        unique.push_back(f);
                    }
                }
                column_data = unique;
            }

            cout << "Select the filter value from below:" << endl;
            for(int i=0; i<column_data.size(); i++){
                cout << i << "." << column_data[i] << endl;
            }
            int index;
            cout << "You: ";
            cin >> index;

            if(index>=0 && index<column_data.size()){
                string search_value = column_data[index];

                vector<int> lookup_result = item_model.filter_list(search_value, col);
                item_view.print_search_result(item_model, search_value, lookup_result, column_name);
            }
        }
    }

    void run(){
        while(true){
            item_model.sync_database();
            table_controller.model.fetch_column_data(item_model);
            item_view.print_main(table_controller);

            // GET USER INPUT
            int user;
            cout << "\nChoose a number (1-7): ";
            cin >> user;

            if(user<=0 || user>7 || cin.fail()){
                cout << "Invalid input. Please select number from 1-7 only." << endl;
                cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;

            }
            switch(user){
                case 1:
                    search_item();
                    break;
                
                case 2:
                    see_item_detail();
                    break;

                case 3:
                    add_item();
                    break;

                case 4:
                    delete_item();
                    break;

                case 5:
                    update_item();
                    break;

                case 6:
                    filter_item();
                    break;

                case 7: {
                    bool confirm_exit = item_view.confirmation_prompt("");
                    if(confirm_exit){
                        cout << "CLOSING PROGRAM..." << endl;
                        return;
                    }
                    break;
                }
            }
        }
    }
};