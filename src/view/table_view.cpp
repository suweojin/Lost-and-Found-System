#include <iostream>
using namespace std;

#include "../model/table_model.cpp"

class TableView{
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
        
        // PRINTS STRING CHARACTERS ONE BY ONE, FILLS EMPTY SPACES WITH " "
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
    void print_table(TableModel model){
        for(int y=0; y<model.height; y++){
            for(int x=1; x<=model.width; x++){
                if(y==0 || y==2 || y==(model.height-1)){
                    if(x%(model.width/model.columns.size())==0){
                        cout << "=x";
                    }
                    else{
                        cout << "=";
                    }
                }
                else{
                    if(x%(model.width/model.columns.size())==0){
                        if(x==model.width && y>2){
                            cout << " | " << y-3;      // prints item indices
                        }
                        else{
                            cout << " |";
                        }
                    }
                    else{
                        int column_num = x/(model.width/model.columns.size());
                        if(y>2){
                            print_row(model.columns[column_num], ROWS, y);
                        }
                        else{
                            print_row(model.columns[column_num], TITLE, y);
                        }
                        x += 28;
                    }
                }
            }
            cout << endl;
        }
    }
};