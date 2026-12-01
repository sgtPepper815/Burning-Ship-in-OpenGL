#include <iostream>
#include <core/application.h>

int main()
{
    try {
        Application app;
        app.init("Burning ship", 1280, 720);
        app.run();
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}