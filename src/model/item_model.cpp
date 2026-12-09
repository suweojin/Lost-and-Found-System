#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
using namespace std;

#include "../helper/input_helper.cpp"
#include "../../database/item_db.cpp"

class ItemModel{
private:
    string toLower(string s) {
        for (char &c : s) c = tolower(static_cast<unsigned char>(c));
        return s;
    }

    string ask_input(string question){
        string input;
        cout << question;
        getline(cin >> ws, input);

        return input;
    }

public:
    ItemDatabase item_db;
    vector<Item> item_list;

    void sync_database(){
        item_db.create_table();
        item_list = item_db.fetch_rows();
    }

    vector<string> get_column_rows(int column_number){
        vector<string> column_rows;

        for(int i=0; i<item_list.size(); i++){
            switch(column_number){
                case 0:
                    column_rows.push_back(item_list[i].item_name);
                    break;
                case 1:
                    column_rows.push_back(item_list[i].item_category);
                    break;
                case 2:
                    column_rows.push_back(item_list[i].place_found);
                    break;
                case 3:
                    column_rows.push_back(item_list[i].date_found);
                    break;
                case 4:
                    column_rows.push_back(item_list[i].time_found);
                    break;
                case 5:
                    if(item_list[i].is_claimed){
                        column_rows.push_back("Claimed");
                    } else{
                        column_rows.push_back("Not Yet Claimed");
                    }
                    break;
                default:
                    cout << "Error: Invalid column number" << endl;
                    return column_rows;
            }
        }

        return column_rows;
    }

    vector<int> search_keywords(string input){
        vector<int> filtered_index;
        stringstream ss(input);
        string word;

        vector<string> name_list = get_column_rows(0);

        // iterate each word in a string(separated by spaces)
        while(ss >> word){
            // compare variable word data to each element inside the name_list
            int index = 0;
            for(const string &name: name_list){
                if(toLower(name).find(toLower(word)) != string::npos){
                    filtered_index.push_back(index);
                }

                index += 1;
            }
        }

        if (!filtered_index.empty()) {
            vector<int> unique;
            for(int i=0; i<filtered_index.size(); i++){
                int element = filtered_index[i];

                if (find(unique.begin(), unique.end(), element) == unique.end()) {
                    unique.push_back(element);
                }
            }

            filtered_index = unique;
        }

        return filtered_index;
    }

    vector<int> filter_list(string input, int col){
        vector<int> filtered_index;

        vector<string> data_list = get_column_rows(col);

        for(int i=0; i<data_list.size(); i++){
            if(input == data_list[i]){
                filtered_index.push_back(i);
            }
        }

        if (!filtered_index.empty()) {
            vector<int> unique;
            for(int i=0; i<filtered_index.size(); i++){
                int element = filtered_index[i];

                if (find(unique.begin(), unique.end(), element) == unique.end()) {
                    unique.push_back(element);
                }
            }

            filtered_index = unique;
        }

        return filtered_index;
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
            item_db.insert_item(new_item);
            cout << "Successfully added a new item!\n" << endl;
        }
    }

    void delete_item(int item_number){
        if(item_number >= 0 && item_number < item_list.size()){
            item_db.delete_item(item_list[item_number].item_id);
            cout << "Successfully Deleted Item Number: " << item_number << endl;
            cout << endl;
        }
    }

    void update_item(Item* item, bool* endFlag){
        char user;
        cout << "You: ";
        cin >> user;

        switch(user){
            case '1':
                char claimed;
                cout << "Is the item already claimed? (Y/n): ";
                cin >> claimed;
                if(claimed=='Y'||claimed=='y'){
                    item->is_claimed = true;
                } else{
                    item->is_claimed = false;
                }
                break;

            case '2':
                item->item_name = ask_input("New value for Item Name: ");
                break;

            case '3':
                item->item_description = ask_input("New value for Item Description: ");
                break;

            case '4':
                item->item_category = ask_input("New value for Item Category: ");
                break;

            case '5':
                item->place_found = ask_input("New value for Item Place Found: ");
                break;

            case '6': {
                // ASK USER TO INPUT DATE IN SEQUENCE (DD -> MM -> YYYY)
                cout << "\nDate when the item was found?" << endl;
                string date_found = input_date();
                item->date_found = date_found;
                break;
            }

            case '7': {
                // Provides the user with predefined choices for time
                cout << "\nTime when the item was found?" << endl;
                string time = input_time();
                if(time==""){
                    *endFlag = true;
                } else{
                    item->time_found = time;
                }
                break;
            }

            case '8': {
                string claimer_name = ask_input("What is the claimer\'s name: ");
                string claimer_contact = ask_input("What is the contact number of the claimer: ");
                cout << "Date when the item was claimed?" << endl;
                string claimed_date = input_date();
                item->claimer_name = claimer_name;
                item->claimer_contact = claimer_contact;
                item->date_claimed = claimed_date;
                break;
            }

            case '0':
                *endFlag = true;
                break;

            default:
                cout << "Error: Invalid input, please try again..." << endl;
                break;
        }
    }
};