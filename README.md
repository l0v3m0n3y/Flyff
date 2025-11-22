# Flyff
api for flyff.com All Game Data from Flyff
# main
```cpp
#include "Flyff.h"
#include <iostream>

int main() {
   Flyff api;

    auto class_list = api.get_class().then([](json::value result) {
        std::cout << result<< std::endl;
    });
    class_list.wait();
    
    return 0;
}
```

# Launch (your script)
```
g++ -std=c++11 -o main main.cpp -lcpprest -lssl -lcrypto -lpthread -lboost_system -lboost_chrono -lboost_thread
./main
```

