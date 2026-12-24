#include <iostream>

#include "pdm/common/project_info.h"

int main() {
    std::cout << "pdm-datamanager vers." << pdm::projectVersion() 
    << " (заглушка)\n";
    return 0;
}