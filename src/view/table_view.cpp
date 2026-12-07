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
                        if(y>2){
                            print_row(model.columns[x/(model.width/model.columns.size())], ROWS, y);
                        }
                        else{
                            print_row(model.columns[x/(model.width/model.columns.size())], TITLE, y);
                        }
                        x += 28;
                    }
                }
            }
            cout << endl;
        }
    }
};