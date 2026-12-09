# Lost and Found System
**Description** <br/>
This project aims to develop a C++ Console-Based Lost and Found System that provides an organized and accessible way to record found items, search for lost belongings, and display item and claimant information. The system will accept inputs such as the item's name, description, last-seen or found location, and the date and time it was last seen. It will also collect the claimant's name and contact information for proper identification and communication regarding the reported item. The system will process the entered information by comparing item descriptions with available records to identify possible matches.

### Usage
1. Clone this reporsitory to your local machinca using this command
```bash
git clone https://github.com/suweojin/Lost-and-Found-System.git
```
2. Check if your machine have C++ already installed. If the command below returns an error, [install C++ with MingW](https://code.visualstudio.com/docs/cpp/config-mingw#_prerequisites) and setup your VS Code terminal before proceeding to the next step
```bash
g++ --version
``` 

3. navigate to `src/` directory and compile the `main.cpp` file
```bash
cd Lost-and-Found-System/src/
g++ main.cpp -o main
./main
```
