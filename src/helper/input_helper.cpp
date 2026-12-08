#include <iostream>
#include <string>
using namespace std;

string input_time(){
    while(true){
        cout << "Type the number of your selected time from the following:" << endl;
        cout << "1.Morning\n2.Noon\n3.Afternoon\n4.Evening\n0.Exit" << endl;

        char user;
        cout << "\nTime when the item was found?" << endl;
        cout << "You: ";
        cin >> user;

        switch(user){
            case '1':
                return "Morning";
            case '2':
                return "Noon";
            case '3':
                return "Afternoon";
            case '4':
                return "Evening";
            case '0':
                return "";
            default:
                cout << "None matches your input, please try again." << endl;
                break;
        };
    }
}

string input_date(){
    unsigned int day, month, year;
    for(int i=0; i<3; i++){
        bool isValid = false;

        unsigned int number;
        do{
            switch(i){
                case 0:
                    cout << "Day (1-31): ";
                    cin >> number;
                    if(number >= 1 && number <= 31){
                        isValid = true;
                        day = number;
                    }
                    break;

                case 1:
                    cout  << "Month (1-12): ";
                    cin >> number;
                    if(number >= 1 && number <= 12){
                        isValid = true;
                        month = number;
                    }
                    break;

                case 2:
                    cout << "Year (Ex: 2026): ";
                    cin >> number;
                    if(number/1000!=0){
                        isValid = true;
                        year = number;
                    }
                    break;
            }
        } while(!isValid);
    }

    string date;
    string str_day = to_string(day);
    date.insert(date.end(), str_day.begin(), str_day.end());
    date.push_back('-');

    string str_month;
    switch(month){
        case 1:
            str_month = "Jan";
            break;
        case 2:
            str_month = "Feb";
            break;
        case 3:
            str_month = "Mar";
            break;
        case 4:
            str_month = "Apr";
            break;
        case 5:
            str_month = "May";
            break;
        case 6:
            str_month = "Jun";
            break;
        case 7:
            str_month = "Jul";
            break;
        case 8:
            str_month = "Aug";
            break;
        case 9:
            str_month = "Sep";
            break;
        case 10:
            str_month = "Oct";
            break;
        case 11:
            str_month = "Nov";
            break;
        case 12:
            str_month = "Dec";
            break;
    }
    date.insert(date.end(), str_month.begin(), str_month.end());
    date.push_back('-');

    string str_year = to_string(year);
    date.insert(date.end(), str_year.begin(), str_year.end());

    return date;
}