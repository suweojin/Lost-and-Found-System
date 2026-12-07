#include "controller/item_controller.cpp"

int main(){
    ItemView view;
    ItemModel model;
    ItemController controller = ItemController(view, model);
    controller.run();

    return 0;
}