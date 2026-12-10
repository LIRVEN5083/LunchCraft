#pragma once

#include <QApplication>
#include <memory>

namespace LunchCraft {

    class QtInit {
    public:
        static std::unique_ptr<QApplication> initApp(int& argc, char** argv);
    };

}
