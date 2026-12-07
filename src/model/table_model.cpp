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

class TableModel{
public:
    int width, height;
    vector<Column> columns;
};