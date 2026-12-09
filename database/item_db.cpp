#include <iostream>
#include <string>
#include <format>
#include <vector>
#include <sqlite3.h>
using namespace std;

typedef struct{
    int item_id;
    string item_name, item_description, item_category, place_found, date_found, time_found;
    bool is_claimed;
    string claimer_name, claimer_contact, date_claimed;
} Item;


class ItemDatabase{
    private:
        sqlite3* db;
        string filename;
        static int item_parse(void* data, int argc, char** argv, char** azColName){
            vector<Item>* list = (vector<Item>*) data;

            Item item;
            for(int i=0; i<argc; i++){
                switch(i){
                    case 0:
                        item.item_id = stoi(argv[i]);
                    case 1:
                        item.item_name = argv[i];
                        break;
                    case 2:
                        item.item_description = argv[i];
                        break;
                    case 3:
                        item.item_category = argv[i];
                        break;
                    case 4:
                        item.place_found = argv[i];
                        break;
                    case 5:
                        item.date_found = argv[i];
                        break;
                    case 6:
                        item.time_found = argv[i];
                        break;
                    case 7:
                        if(stoi(argv[i])){
                            item.is_claimed = true;
                        } else{
                            item.is_claimed = false;
                        }
                        break;
                    case 8:
                        if(argv[i]){
                            item.claimer_name = argv[i];
                        }
                        break;
                    case 9:
                        if(argv[i]){
                            item.claimer_contact = argv[i];
                        }
                        break;
                    case 10:
                        if(argv[i]){
                            item.date_claimed = argv[i];
                        }
                        break;
                }
            }
            list->push_back(item);

            return 0;
        }

    public:
        ItemDatabase(){
            filename = "../database/item_db.sqlite3";
        }

        void create_table(){
            string query = "CREATE TABLE IF NOT EXISTS Items("
                           "IID INTEGER PRIMARY KEY, iname TEXT NOT NULL, idescription TEXT NOT NULL, icategory TEXT NOT NULL,"
                           "iplace TEXT NOT NULL, idate TEXT NOT NULL, itime TEXT NOT NULL, status INTEGER NOT NULL, cname TEXT, ccontact TEXT, cdate TEXT);";

            sqlite3_open(filename.c_str(), &db);

            int result = sqlite3_exec(db, query.c_str(), NULL, 0, NULL);
            if(result != SQLITE_OK){
                return;
            }

            sqlite3_close(db);
        }

        vector<Item> fetch_rows(){
            vector<Item> list;

            string query = "SELECT * FROM Items;";

            sqlite3_open(filename.c_str(), &db);

            int result = sqlite3_exec(db, query.c_str(), item_parse, &list, NULL);
            if(result != SQLITE_OK){
                return list;
            }

            sqlite3_close(db);
            return list;
        }

        int insert_item(Item item){

            string iname, idescription, icategory, iplace, idate, itime, cname, ccontact, cdate;
            int status;

            iname = item.item_name;
            idescription = item.item_description;
            icategory = item.item_category;
            iplace = item.place_found;
            idate = item.date_found;
            itime = item.time_found;
            status = item.is_claimed;
            cname = item.claimer_name;
            ccontact = item.claimer_contact;
            cdate = item.date_claimed;


            string query = format("INSERT INTO Items(iname, idescription, icategory, iplace, idate, itime, status, cname, ccontact, cdate) VALUES(\"{}\", \"{}\", \"{}\", \"{}\", \"{}\", \"{}\", {}, \"{}\", \"{}\", \"{}\");",
            iname, idescription, icategory, iplace, idate, itime, status, cname, ccontact, cdate);

            sqlite3_open(filename.c_str(), &db);

            char* err_mess;
            int result = sqlite3_exec(db, query.c_str(), NULL, NULL, &err_mess);
            if(result != SQLITE_OK){
                return 1;
            }

            sqlite3_close(db);
            return 0;
        }

        int delete_item(int item_id){
            string query = format("DELETE FROM Items WHERE IID={};", item_id);

            sqlite3_open(filename.c_str(), &db);

            int result = sqlite3_exec(db, query.c_str(), NULL, NULL, NULL);
            if(result != SQLITE_OK){
                return 1;
            }

            sqlite3_close(db);
            return 0;
        }

        int update_item(Item item){
            string iname, idescription, icategory, iplace, idate, itime, cname, ccontact, cdate;
            int IID, status;

            IID = item.item_id;
            iname = item.item_name;
            idescription = item.item_description;
            icategory = item.item_category;
            iplace = item.place_found;
            idate = item.date_found;
            itime = item.time_found;
            status = item.is_claimed;
            cname = item.claimer_name;
            ccontact = item.claimer_contact;
            cdate = item.date_claimed;

            string query = format("UPDATE Items SET iname=\"{}\", idescription=\"{}\",icategory=\"{}\",iplace=\"{}\",idate=\"{}\", itime=\"{}\",status={}, cname=\"{}\",ccontact=\"{}\",cdate=\"{}\" WHERE IID={}",
            iname, idescription, icategory, iplace, idate, itime, status, cname, ccontact, cdate, IID);

            sqlite3_open(filename.c_str(), &db);

            int result = sqlite3_exec(db, query.c_str(), NULL, NULL, NULL);
            if(result != SQLITE_OK){
                return 1;
            }

            sqlite3_close(db);

            return 0;
        }
};