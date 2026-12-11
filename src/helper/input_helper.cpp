#include <iostream>
#include <string>
#include <vector>
#include <ctime>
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

vector<int> fetch_current_date(){
    time_t timestamp = time(&timestamp);
    struct tm datetime = *localtime(&timestamp);

    int day = datetime.tm_mday;
    int month = datetime.tm_mon + 1;
    int year = datetime.tm_year  + 1900;

    vector<int> current_date = {day,month,year};

    return current_date;
}

string input_date(){
    unsigned int day, month, year;
    vector<int> current_date = fetch_current_date();    // return: {day, month, year}

    for(int i=0; i<3; i++){
        bool isValid = false;

        unsigned int number;
        do{
            switch(i){
                case 0:
                    cout << "Year (Ex: 2026): ";
                    cin >> number;
                    if(number/1000!=0 && number<=current_date[2]){
                        isValid = true;
                        year = number;
                    } else{
                        cout << "Error: Invalid year input value, try again." << endl;
                    }
                    break;

                case 1:
                    cout  << "Month (1-12): ";
                    cin >> number;
                    if(number >= 1 && number <= 12){
                        if(current_date[2] == year && number>current_date[1]){
                            cout << "Error: Invalid month input value, try again." << endl;
                            break;
                        }

                        isValid = true;
                        month = number;
                    }
                    break;

                case 2:
                    cout << "Day (1-31): ";
                    cin >> number;
                    if(number >= 1 && number <= 31){
                        if(current_date[2] == year && current_date[1] == month && number>current_date[0]){
                            cout << "Error: Invalid day input value, try again." << endl;
                            break;
                        }

                        isValid = true;
                        day = number;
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