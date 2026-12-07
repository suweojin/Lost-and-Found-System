#include <iostream>
#include <string>
#include <vector>

using namespace std;

typedef struct {
    string title;
    vector<string> rows;
} Column;
enum Column_Data{
    TITLE, ROWS
};

class Table{
    private:
        void print_row(Column column, Column_Data column_data, int row){
            string text;
            if(column_data==TITLE){
                text = column.title;
            }
            else if(column_data==ROWS){
                if(column.rows.size() > 0){
                    text = column.rows[row-3];
                }
            }
            
            for(int i=0; i<29; i++){
                if(i<text.size()){
                    cout << text[i];
                }
                else{
                    cout << " ";
                }
            }
        }

    public:
        int width, height;
        vector<Column> columns;
        
        Table(){
            width = 120;
            height = 4;

            // INITIALIZE COLUMNS
            Column item_name;
            Column item_category;
            Column item_date_found;
            Column item_time_found;

            // INITIALIZE COLUMN DETAILS
            item_name.title = "Name";
            item_category.title = "Category";
            item_date_found.title = "Date Found";
            item_time_found.title = "Time Found";

            columns.push_back(item_name); 
            columns.push_back(item_category); 
            columns.push_back(item_date_found); 
            columns.push_back(item_time_found); 
        }

        void print_table(){
            for(int y=0; y<height; y++){
                for(int x=1; x<=width; x++){
                    if(y==0 || y==2 || y==(height-1)){
                        if(x%(width/columns.size())==0){
                            cout << "=x";
                        }
                        else{
                            cout << "=";
                        }
                    }
                    else{
                        if(x%(width/columns.size())==0){
                            if(x==width && y>2){
                                cout << " | " << y-3;      // prints item indices
                            }
                            else{
                                cout << " |";
                            }
                        }
                        else{
                            if(y>2){
                                print_row(columns[x/(width/columns.size())], ROWS, y);
                            }
                            else{
                                print_row(columns[x/(width/columns.size())], TITLE, y);
                            }
                            x += 28;
                        }
                    }
                }
                cout << endl;
            } 
        }
};