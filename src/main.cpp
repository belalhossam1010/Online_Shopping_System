#include "Product/ProductManager.h"
#include "UserManager.h"
#include "Orders/OrderManager.h"
#include "Files/FileManager.h"
#include "Menu/Menu.h"
#include <iostream>
using namespace std;

int main() {
    // Create the managers (each one owns its linked lists)
    ProductManager productMNGR;
    UserManager    userMNGR;
    OrderManager   orderMNGR;

    // tell the FileManager where the 4 data files are
    FileManager fileMNGR("data/products.txt",
                         "data/users.txt",
                         "data/orders.txt",
                         "data/returns.txt");

    // Load everything into the linked lists.
    // First run: the files don't exist yet  so the default data is used
    //  and saved right away, which creates the files
    if (!fileMNGR.loadAll(productMNGR, userMNGR, orderMNGR)) {
        cout << "First run: starting with the default data.\n";
        fileMNGR.saveAll(productMNGR, userMNGR, orderMNGR);
    }

    //Run the menus until the user chooses Exit
    Menu menu(productMNGR, userMNGR, orderMNGR, fileMNGR);
    menu.run();

    return 0;
}