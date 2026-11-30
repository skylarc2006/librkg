#ifndef RKG_TEST_HEADER_HPP
#define RKG_TEST_HEADER_HPP

#include <rkg/header/Header.hpp>

/// @brief Asserts every field of the header of JC_LC_Compressed.rkg.
void assertJcHeader(const rkg::header::Header &header);

void testHeader();

#endif // RKG_TEST_HEADER_HPP
