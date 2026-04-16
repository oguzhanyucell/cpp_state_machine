#include <iostream>
#include "ILogger.hpp"
#include "StateMachine.hpp"

int main() {

    auto multiLogger = std::make_unique<MultiLogger>();
    multiLogger->addLogger(std::make_unique<ConsoleLogger>());
    multiLogger->addLogger(std::make_unique<FileLogger>("app.log"));

    LoggerManager::init(std::move(multiLogger));


    StateMachine stateMachine;
    stateMachine.run();

    return 0;
}