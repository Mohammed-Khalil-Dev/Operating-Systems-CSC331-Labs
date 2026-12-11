#include <iostream>
#include <thread>
#include <mutex>
using namespace std;

int ware_house_stock = 20;
const int CUSTOMER_COUNT = 10; 
mutex m;
void generate_purchase(int cusnum) {
    int quantity  = cusnum % 6;
    if (ware_house_stock - quantity <= 0) {
        return;
    }
    m.lock();
    ware_house_stock = ware_house_stock - quantity;
    m.unlock();
    cout << "customer id: " << cusnum << " requested quantity: " << quantity
    << " remaining stock: " << ware_house_stock << endl;
    return;    
   
}
int main() {
    thread customer_threads[CUSTOMER_COUNT];
    for (int i = 0; i < (CUSTOMER_COUNT - 1); i++) {
        customer_threads[i] = thread(generate_purchase, i);
    }
    for (int i = 0; i < (CUSTOMER_COUNT - 1); i++) {
        customer_threads[i].join();
    }
    return EXIT_SUCCESS;

}