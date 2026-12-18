#include "test_combo.hpp"
#include "test_crc.hpp"
#include "test_date.hpp"
#include "test_footer.hpp"
#include "test_ghost.hpp"
#include "test_ghost_collection.hpp"
#include "test_header.hpp"
#include "test_header_enums.hpp"
#include "test_in_game_time.hpp"
#include "test_input_data.hpp"
#include "test_location.hpp"
#include "test_mii.hpp"
#include <iostream>

int main() {
    testInGameTime();
    std::cout << "InGameTime tests passed.\n";
    testHeaderEnums();
    std::cout << "Header enum tests passed.\n";
    testCombo();
    std::cout << "Combo tests passed.\n";
    testDate();
    std::cout << "Date tests passed.\n";
    testLocation();
    std::cout << "Location tests passed.\n";
    testMii();
    std::cout << "Mii tests passed.\n";
    testCrc();
    std::cout << "CRC tests passed.\n";
    testHeader();
    std::cout << "Header tests passed.\n";
    testInputData();
    std::cout << "Input data tests passed.\n";
    testFooter();
    std::cout << "Footer tests passed.\n";
    testGhost();
    std::cout << "Ghost tests passed.\n";
    testGhostCollection();
    std::cout << "Ghost collection tests passed.\n";

    std::cout << "All tests passed.\n";
    return 0;
}
