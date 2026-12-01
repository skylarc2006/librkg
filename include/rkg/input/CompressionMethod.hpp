#ifndef RKG_COMPRESSION_METHOD_HPP
#define RKG_COMPRESSION_METHOD_HPP

namespace rkg::input {

/// @brief Which Yaz1 compressor variant is used to compress a ghost's input data
enum class CompressionMethod {
    /// @brief Vanilla Mario Kart Wii's standard Yaz1 compressor
    Vanilla,
    /// @brief CTGP-R's Yaz1 variant: all-literal encoding, no back-reference search
    CTGP,
    /// @brief MKW-SP's Yaz1 variant: greedy back-reference matching, no lookahead
    SP,
};

} // namespace rkg::input

#endif // RKG_COMPRESSION_METHOD_HPP
