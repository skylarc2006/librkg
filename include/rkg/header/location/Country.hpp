#ifndef RKG_COUNTRY_HPP
#define RKG_COUNTRY_HPP

#include <array>
#include <cstddef>
#include <cstdint>
#include <ostream>
#include <string_view>
#include <variant>

namespace rkg::header::location {

/// @brief Represents every available country from a Mario Kart Wii ghost.
enum class Country : std::uint16_t {
    Japan,
    Antarctica,
    Bonaire,
    CaribbeanNetherlands,
    FalklandIslands,
    Saba,
    Scotland,
    SintEustatius,
    Wales,
    SintMaarten,
    Anguilla,
    AntiguaAndBarbuda,
    Argentina,
    Aruba,
    Bahamas,
    Barbados,
    Belize,
    Bolivia,
    Brazil,
    BritishVirginIslands,
    Canada,
    CaymanIslands,
    Chile,
    Colombia,
    CostaRica,
    Dominica,
    DominicanRepublic,
    Ecuador,
    ElSalvador,
    FrenchGuiana,
    Grenada,
    Guadeloupe,
    Guatemala,
    Guyana,
    Haiti,
    Honduras,
    Jamaica,
    Martinique,
    Mexico,
    Montserrat,
    Curacao,
    Nicaragua,
    Panama,
    Paraguay,
    Peru,
    StKittsAndNevis,
    StLucia,
    StVincentAndTheGrenadines,
    Suriname,
    TrinidadAndTobago,
    TurksAndCaicosIslands,
    UnitedStates,
    Uruguay,
    USVirginIslands,
    Venezuela,
    Armenia,
    Belarus,
    Georgia,
    Kosovo,
    Abkhazia,
    Artsakh,
    Catalonia,
    NorthernCyprus,
    England,
    SouthOssetia,
    Transnistria,
    Bougainville,
    Aland,
    FaroeIslands,
    Albania,
    Australia,
    Austria,
    Belgium,
    BosniaAndHerzegovina,
    Botswana,
    Bulgaria,
    Croatia,
    Cyprus,
    Czechia,
    Denmark,
    Estonia,
    Finland,
    France,
    Germany,
    Greece,
    Hungary,
    Iceland,
    Ireland,
    Italy,
    Latvia,
    Lesotho,
    Liechtenstein,
    Lithuania,
    Luxembourg,
    NorthMacedonia,
    Malta,
    Montenegro,
    Mozambique,
    Namibia,
    Netherlands,
    NewZealand,
    Norway,
    Poland,
    Portugal,
    Romania,
    Russia,
    Serbia,
    Slovakia,
    Slovenia,
    SouthAfrica,
    Spain,
    Eswatini,
    Sweden,
    Switzerland,
    Turkey,
    UnitedKingdom,
    Zambia,
    Zimbabwe,
    Azerbaijan,
    Mauritania,
    Mali,
    Niger,
    Chad,
    Sudan,
    Eritrea,
    Djibouti,
    Somalia,
    Andorra,
    Gibraltar,
    Guernsey,
    IsleOfMan,
    Jersey,
    Monaco,
    Taiwan,
    Cambodia,
    Laos,
    Mongolia,
    Myanmar,
    Nepal,
    Vietnam,
    NorthKorea,
    SouthKorea,
    Bangladesh,
    Bhutan,
    Brunei,
    Maldives,
    SriLanka,
    TimorLeste,
    BritishIndianOceanTerritory,
    HongKong,
    Macao,
    CookIslands,
    Niue,
    NorfolkIsland,
    NorthernMarianaIslands,
    AmericanSamoa,
    Guam,
    Indonesia,
    Singapore,
    Thailand,
    Philippines,
    Malaysia,
    SaintBarthelemy,
    SaintMartin,
    SaintPierreAndMiquelon,
    China,
    Afghanistan,
    Kazakhstan,
    Kyrgyzstan,
    Pakistan,
    Tajikistan,
    Turkmenistan,
    Uzbekistan,
    UAE,
    India,
    Egypt,
    Oman,
    Qatar,
    Kuwait,
    SaudiArabia,
    Syria,
    Bahrain,
    Jordan,
    Iran,
    Iraq,
    Israel,
    Lebanon,
    Palestine,
    Yemen,
    SanMarino,
    VaticanCity,
    Bermuda,
    FrenchPolynesia,
    Reunion,
    Mayotte,
    NewCaledonia,
    WallisAndFutuna,
    Nigeria,
    Angola,
    Ghana,
    Togo,
    Benin,
    BurkinaFaso,
    IvoryCoast,
    Liberia,
    SierraLeone,
    Guinea,
    GuineaBissau,
    Senegal,
    TheGambia,
    CapeVerde,
    SaintHelenaAscensionAndTristanDaCunha,
    Moldova,
    Ukraine,
    Cameroon,
    CentralAfricanRepublic,
    DemocraticRepublicOfTheCongo,
    RepublicOfTheCongo,
    EquatorialGuinea,
    Gabon,
    SaoTomeAndPrincipe,
    Algeria,
    Ethiopia,
    Libya,
    Morocco,
    SouthSudan,
    Tunisia,
    SahrawiArabDemocraticRepublic,
    Somaliland,
    Cuba,
    Burundi,
    Comoros,
    Kenya,
    Madagascar,
    Malawi,
    Mauritius,
    Rwanda,
    Seychelles,
    Tanzania,
    Uganda,
    FrenchSouthernAndAntarcticLands,
    PitcairnIslands,
    BritishAntarcticTerritory,
    SouthGeorgiaAndTheSouthSandwichIslands,
    FederatedStatesOfMicronesia,
    Fiji,
    Kiribati,
    MarshallIslands,
    Nauru,
    Palau,
    PapuaNewGuinea,
    Samoa,
    SolomonIslands,
    Tokelau,
    Tonga,
    Tuvalu,
    Vanuatu,
    ChristmasIsland,
    CocosKeelingIslands,
    PuertoRico,
    Greenland,
    NotSet,
};

inline constexpr std::size_t kCountryCount{262};

enum class CountryError {
    NonexistentCountry,
};

namespace detail {

inline constexpr std::array<std::uint8_t, kCountryCount> kCountryIds{
        0x01, // Japan
        0x02, // Antarctica
        0x03, // Bonaire
        0x03, // CaribbeanNetherlands
        0x04, // FalklandIslands
        0x05, // Saba
        0x05, // Scotland
        0x06, // SintEustatius
        0x06, // Wales
        0x07, // SintMaarten
        0x08, // Anguilla
        0x09, // AntiguaAndBarbuda
        0x0A, // Argentina
        0x0B, // Aruba
        0x0C, // Bahamas
        0x0D, // Barbados
        0x0E, // Belize
        0x0F, // Bolivia
        0x10, // Brazil
        0x11, // BritishVirginIslands
        0x12, // Canada
        0x13, // CaymanIslands
        0x14, // Chile
        0x15, // Colombia
        0x16, // CostaRica
        0x17, // Dominica
        0x18, // DominicanRepublic
        0x19, // Ecuador
        0x1A, // ElSalvador
        0x1B, // FrenchGuiana
        0x1C, // Grenada
        0x1D, // Guadeloupe
        0x1E, // Guatemala
        0x1F, // Guyana
        0x20, // Haiti
        0x21, // Honduras
        0x22, // Jamaica
        0x23, // Martinique
        0x24, // Mexico
        0x25, // Montserrat
        0x26, // Curacao
        0x27, // Nicaragua
        0x28, // Panama
        0x29, // Paraguay
        0x2A, // Peru
        0x2B, // StKittsAndNevis
        0x2C, // StLucia
        0x2D, // StVincentAndTheGrenadines
        0x2E, // Suriname
        0x2F, // TrinidadAndTobago
        0x30, // TurksAndCaicosIslands
        0x31, // UnitedStates
        0x32, // Uruguay
        0x33, // USVirginIslands
        0x34, // Venezuela
        0x35, // Armenia
        0x36, // Belarus
        0x37, // Georgia
        0x38, // Kosovo
        0x39, // Abkhazia
        0x3A, // Artsakh
        0x3A, // Catalonia
        0x3B, // NorthernCyprus
        0x3B, // England
        0x3C, // SouthOssetia
        0x3D, // Transnistria
        0x3D, // Bougainville
        0x3E, // Aland
        0x3F, // FaroeIslands
        0x40, // Albania
        0x41, // Australia
        0x42, // Austria
        0x43, // Belgium
        0x44, // BosniaAndHerzegovina
        0x45, // Botswana
        0x46, // Bulgaria
        0x47, // Croatia
        0x48, // Cyprus
        0x49, // Czechia
        0x4A, // Denmark
        0x4B, // Estonia
        0x4C, // Finland
        0x4D, // France
        0x4E, // Germany
        0x4F, // Greece
        0x50, // Hungary
        0x51, // Iceland
        0x52, // Ireland
        0x53, // Italy
        0x54, // Latvia
        0x55, // Lesotho
        0x56, // Liechtenstein
        0x57, // Lithuania
        0x58, // Luxembourg
        0x59, // NorthMacedonia
        0x5A, // Malta
        0x5B, // Montenegro
        0x5C, // Mozambique
        0x5D, // Namibia
        0x5E, // Netherlands
        0x5F, // NewZealand
        0x60, // Norway
        0x61, // Poland
        0x62, // Portugal
        0x63, // Romania
        0x64, // Russia
        0x65, // Serbia
        0x66, // Slovakia
        0x67, // Slovenia
        0x68, // SouthAfrica
        0x69, // Spain
        0x6A, // Eswatini
        0x6B, // Sweden
        0x6C, // Switzerland
        0x6D, // Turkey
        0x6E, // UnitedKingdom
        0x6F, // Zambia
        0x70, // Zimbabwe
        0x71, // Azerbaijan
        0x72, // Mauritania
        0x73, // Mali
        0x74, // Niger
        0x75, // Chad
        0x76, // Sudan
        0x77, // Eritrea
        0x78, // Djibouti
        0x79, // Somalia
        0x7A, // Andorra
        0x7B, // Gibraltar
        0x7C, // Guernsey
        0x7D, // IsleOfMan
        0x7E, // Jersey
        0x7F, // Monaco
        0x80, // Taiwan
        0x81, // Cambodia
        0x82, // Laos
        0x83, // Mongolia
        0x84, // Myanmar
        0x85, // Nepal
        0x86, // Vietnam
        0x87, // NorthKorea
        0x88, // SouthKorea
        0x89, // Bangladesh
        0x8A, // Bhutan
        0x8B, // Brunei
        0x8C, // Maldives
        0x8D, // SriLanka
        0x8E, // TimorLeste
        0x8F, // BritishIndianOceanTerritory
        0x90, // HongKong
        0x91, // Macao
        0x92, // CookIslands
        0x93, // Niue
        0x94, // NorfolkIsland
        0x95, // NorthernMarianaIslands
        0x96, // AmericanSamoa
        0x97, // Guam
        0x98, // Indonesia
        0x99, // Singapore
        0x9A, // Thailand
        0x9B, // Philippines
        0x9C, // Malaysia
        0x9D, // SaintBarthelemy
        0x9E, // SaintMartin
        0x9F, // SaintPierreAndMiquelon
        0xA0, // China
        0xA1, // Afghanistan
        0xA2, // Kazakhstan
        0xA3, // Kyrgyzstan
        0xA4, // Pakistan
        0xA5, // Tajikistan
        0xA6, // Turkmenistan
        0xA7, // Uzbekistan
        0xA8, // UAE
        0xA9, // India
        0xAA, // Egypt
        0xAB, // Oman
        0xAC, // Qatar
        0xAD, // Kuwait
        0xAE, // SaudiArabia
        0xAF, // Syria
        0xB0, // Bahrain
        0xB1, // Jordan
        0xB2, // Iran
        0xB3, // Iraq
        0xB4, // Israel
        0xB5, // Lebanon
        0xB6, // Palestine
        0xB7, // Yemen
        0xB8, // SanMarino
        0xB9, // VaticanCity
        0xBA, // Bermuda
        0xBB, // FrenchPolynesia
        0xBC, // Reunion
        0xBD, // Mayotte
        0xBE, // NewCaledonia
        0xBF, // WallisAndFutuna
        0xC0, // Nigeria
        0xC1, // Angola
        0xC2, // Ghana
        0xC3, // Togo
        0xC4, // Benin
        0xC5, // BurkinaFaso
        0xC6, // IvoryCoast
        0xC7, // Liberia
        0xC8, // SierraLeone
        0xC9, // Guinea
        0xCA, // GuineaBissau
        0xCB, // Senegal
        0xCC, // TheGambia
        0xCD, // CapeVerde
        0xCE, // SaintHelenaAscensionAndTristanDaCunha
        0xCF, // Moldova
        0xD0, // Ukraine
        0xD1, // Cameroon
        0xD2, // CentralAfricanRepublic
        0xD3, // DemocraticRepublicOfTheCongo
        0xD4, // RepublicOfTheCongo
        0xD5, // EquatorialGuinea
        0xD6, // Gabon
        0xD7, // SaoTomeAndPrincipe
        0xD8, // Algeria
        0xD9, // Ethiopia
        0xDA, // Libya
        0xDB, // Morocco
        0xDC, // SouthSudan
        0xDD, // Tunisia
        0xDE, // SahrawiArabDemocraticRepublic
        0xDF, // Somaliland
        0xDF, // Cuba
        0xE0, // Burundi
        0xE1, // Comoros
        0xE2, // Kenya
        0xE3, // Madagascar
        0xE4, // Malawi
        0xE5, // Mauritius
        0xE6, // Rwanda
        0xE7, // Seychelles
        0xE8, // Tanzania
        0xE9, // Uganda
        0xEA, // FrenchSouthernAndAntarcticLands
        0xEB, // PitcairnIslands
        0xEC, // BritishAntarcticTerritory
        0xED, // SouthGeorgiaAndTheSouthSandwichIslands
        0xEE, // FederatedStatesOfMicronesia
        0xEF, // Fiji
        0xF0, // Kiribati
        0xF1, // MarshallIslands
        0xF2, // Nauru
        0xF3, // Palau
        0xF4, // PapuaNewGuinea
        0xF5, // Samoa
        0xF6, // SolomonIslands
        0xF7, // Tokelau
        0xF8, // Tonga
        0xF9, // Tuvalu
        0xFA, // Vanuatu
        0xFB, // ChristmasIsland
        0xFC, // CocosKeelingIslands
        0xFD, // PuertoRico
        0xFE, // Greenland
        0xFF, // NotSet
};

inline constexpr std::array<std::string_view, kCountryCount> kCountryNames{
        "Japan",
        "Antarctica",
        "Bonaire",
        "Caribbean Netherlands",
        "Falkland Islands",
        "Saba",
        "Scotland",
        "Sint Eustatius",
        "Wales",
        "Sint Maarten",
        "Anguilla",
        "Antigua and Barbuda",
        "Argentina",
        "Aruba",
        "Bahamas",
        "Barbados",
        "Belize",
        "Bolivia",
        "Brazil",
        "British Virgin Islands",
        "Canada",
        "Cayman Islands",
        "Chile",
        "Colombia",
        "Costa Rica",
        "Dominica",
        "Dominican Republic",
        "Ecuador",
        "El Salvador",
        "French Guiana",
        "Grenada",
        "Guadeloupe",
        "Guatemala",
        "Guyana",
        "Haiti",
        "Honduras",
        "Jamaica",
        "Martinique",
        "Mexico",
        "Montserrat",
        "Curaçao",
        "Nicaragua",
        "Panama",
        "Paraguay",
        "Peru",
        "St. Kitts and Nevis",
        "St. Lucia",
        "St. Vincent and the Grenadines",
        "Suriname",
        "Trinidad and Tobago",
        "Turks and Caicos Islands",
        "United States",
        "Uruguay",
        "US Virgin Islands",
        "Venezuela",
        "Armenia",
        "Belarus",
        "Georgia",
        "Kosovo",
        "Abkhazia",
        "Artsakh",
        "Catalonia",
        "Northern Cyprus",
        "England",
        "South Ossetia",
        "Transnistria",
        "Bougainville",
        "Åland",
        "Faroe Islands",
        "Albania",
        "Australia",
        "Austria",
        "Belgium",
        "Bosnia & Herzegovina",
        "Botswana",
        "Bulgaria",
        "Croatia",
        "Cyprus",
        "Czechia",
        "Denmark",
        "Estonia",
        "Finland",
        "France",
        "Germany",
        "Greece",
        "Hungary",
        "Iceland",
        "Ireland",
        "Italy",
        "Latvia",
        "Lesotho",
        "Liechtenstein",
        "Lithuania",
        "Luxembourg",
        "North Macedonia",
        "Malta",
        "Montenegro",
        "Mozambique",
        "Namibia",
        "Netherlands",
        "New Zealand",
        "Norway",
        "Poland",
        "Portugal",
        "Romania",
        "Russia",
        "Serbia",
        "Slovakia",
        "Slovenia",
        "South Africa",
        "Spain",
        "Eswatini",
        "Sweden",
        "Switzerland",
        "Turkey",
        "United Kingdom",
        "Zambia",
        "Zimbabwe",
        "Azerbaijan",
        "Mauritania",
        "Mali",
        "Niger",
        "Chad",
        "Sudan",
        "Eritrea",
        "Djibouti",
        "Somalia",
        "Andorra",
        "Gibraltar",
        "Guernsey",
        "Isle of Man",
        "Jersey",
        "Monaco",
        "Taiwan",
        "Cambodia",
        "Laos",
        "Mongolia",
        "Myanmar",
        "Nepal",
        "Vietnam",
        "North Korea",
        "South Korea",
        "Bangladesh",
        "Bhutan",
        "Brunei",
        "Maldives",
        "Sri Lanka",
        "Timor-Leste",
        "British Indian Ocean Territory",
        "Hong Kong",
        "Macao",
        "Cook Islands",
        "Niue",
        "Norfolk Island",
        "Northern Mariana Islands",
        "American Samoa",
        "Guam",
        "Indonesia",
        "Singapore",
        "Thailand",
        "Philippines",
        "Malaysia",
        "Saint Barthélemy",
        "Saint Martin",
        "Saint Pierre and Miquelon",
        "China",
        "Afghanistan",
        "Kazakhstan",
        "Kyrgyzstan",
        "Pakistan",
        "Tajikistan",
        "Turkmenistan",
        "Uzbekistan",
        "U.A.E",
        "India",
        "Egypt",
        "Oman",
        "Qatar",
        "Kuwait",
        "Saudi Arabia",
        "Syria",
        "Bahrain",
        "Jordan",
        "Iran",
        "Iraq",
        "Israel",
        "Lebanon",
        "State of Palestine",
        "Yemen",
        "San Marino",
        "Vatican City",
        "Bermuda",
        "French Polynesia",
        "Réunion",
        "Mayotte",
        "New Caledonia",
        "Wallis and Futuna",
        "Nigeria",
        "Angola",
        "Ghana",
        "Togo",
        "Benin",
        "Burkina Faso",
        "Côte d'Ivoire",
        "Liberia",
        "Sierra Leone",
        "Guinea",
        "Guinea-Bissau",
        "Senegal",
        "The Gambia",
        "Cape Verde",
        "Saint Helena, Ascension and Tristan da Cunha",
        "Moldova",
        "Ukraine",
        "Cameroon",
        "Central African Republic",
        "Democratic Republic of the Congo",
        "Republic of the Congo",
        "Equatorial Guinea",
        "Gabon",
        "São Tomé and Príncipe",
        "Algeria",
        "Ethiopia",
        "Libya",
        "Morocco",
        "South Sudan",
        "Tunisia",
        "Sahrawi Arab Democratic Republic",
        "Somaliland",
        "Cuba",
        "Burundi",
        "Comoros",
        "Kenya",
        "Madagascar",
        "Malawi",
        "Mauritius",
        "Rwanda",
        "Seychelles",
        "Tanzania",
        "Uganda",
        "French Southern and Antarctic Lands",
        "Pitcairn Islands",
        "British Antarctic Territory",
        "South Georgia and the South Sandwich Islands",
        "Federated States of Micronesia",
        "Fiji",
        "Kiribati",
        "Marshall Islands",
        "Nauru",
        "Palau",
        "Papua New Guinea",
        "Samoa",
        "Solomon Islands",
        "Tokelau",
        "Tonga",
        "Tuvalu",
        "Vanuatu",
        "Christmas Island",
        "Cocos (Keeling) Islands",
        "Puerto Rico",
        "Greenland",
        "Not Set",
};

} // namespace detail

/// @brief Returns the raw country ID stored in ghost files for the given country.
[[nodiscard]] constexpr std::uint8_t toByte(const Country country) {
    return detail::kCountryIds[static_cast<std::size_t>(country)];
}

/// @brief Converts a raw country ID into a Country.
[[nodiscard]] constexpr std::variant<Country, CountryError> countryFromByte(
        const std::uint8_t byte) {
    switch (byte) {
    case 0x01:
        return Country::Japan;
    case 0x02:
        return Country::Antarctica;
    case 0x03:
        return Country::Bonaire;
    case 0x04:
        return Country::FalklandIslands;
    case 0x05:
        return Country::Saba;
    case 0x06:
        return Country::SintEustatius;
    case 0x07:
        return Country::SintMaarten;
    case 0x08:
        return Country::Anguilla;
    case 0x09:
        return Country::AntiguaAndBarbuda;
    case 0x0A:
        return Country::Argentina;
    case 0x0B:
        return Country::Aruba;
    case 0x0C:
        return Country::Bahamas;
    case 0x0D:
        return Country::Barbados;
    case 0x0E:
        return Country::Belize;
    case 0x0F:
        return Country::Bolivia;
    case 0x10:
        return Country::Brazil;
    case 0x11:
        return Country::BritishVirginIslands;
    case 0x12:
        return Country::Canada;
    case 0x13:
        return Country::CaymanIslands;
    case 0x14:
        return Country::Chile;
    case 0x15:
        return Country::Colombia;
    case 0x16:
        return Country::CostaRica;
    case 0x17:
        return Country::Dominica;
    case 0x18:
        return Country::DominicanRepublic;
    case 0x19:
        return Country::Ecuador;
    case 0x1A:
        return Country::ElSalvador;
    case 0x1B:
        return Country::FrenchGuiana;
    case 0x1C:
        return Country::Grenada;
    case 0x1D:
        return Country::Guadeloupe;
    case 0x1E:
        return Country::Guatemala;
    case 0x1F:
        return Country::Guyana;
    case 0x20:
        return Country::Haiti;
    case 0x21:
        return Country::Honduras;
    case 0x22:
        return Country::Jamaica;
    case 0x23:
        return Country::Martinique;
    case 0x24:
        return Country::Mexico;
    case 0x25:
        return Country::Montserrat;
    case 0x26:
        return Country::Curacao;
    case 0x27:
        return Country::Nicaragua;
    case 0x28:
        return Country::Panama;
    case 0x29:
        return Country::Paraguay;
    case 0x2A:
        return Country::Peru;
    case 0x2B:
        return Country::StKittsAndNevis;
    case 0x2C:
        return Country::StLucia;
    case 0x2D:
        return Country::StVincentAndTheGrenadines;
    case 0x2E:
        return Country::Suriname;
    case 0x2F:
        return Country::TrinidadAndTobago;
    case 0x30:
        return Country::TurksAndCaicosIslands;
    case 0x31:
        return Country::UnitedStates;
    case 0x32:
        return Country::Uruguay;
    case 0x33:
        return Country::USVirginIslands;
    case 0x34:
        return Country::Venezuela;
    case 0x35:
        return Country::Armenia;
    case 0x36:
        return Country::Belarus;
    case 0x37:
        return Country::Georgia;
    case 0x38:
        return Country::Kosovo;
    case 0x39:
        return Country::Abkhazia;
    case 0x3A:
        return Country::Artsakh;
    case 0x3B:
        return Country::NorthernCyprus;
    case 0x3C:
        return Country::SouthOssetia;
    case 0x3D:
        return Country::Transnistria;
    case 0x3E:
        return Country::Aland;
    case 0x3F:
        return Country::FaroeIslands;
    case 0x40:
        return Country::Albania;
    case 0x41:
        return Country::Australia;
    case 0x42:
        return Country::Austria;
    case 0x43:
        return Country::Belgium;
    case 0x44:
        return Country::BosniaAndHerzegovina;
    case 0x45:
        return Country::Botswana;
    case 0x46:
        return Country::Bulgaria;
    case 0x47:
        return Country::Croatia;
    case 0x48:
        return Country::Cyprus;
    case 0x49:
        return Country::Czechia;
    case 0x4A:
        return Country::Denmark;
    case 0x4B:
        return Country::Estonia;
    case 0x4C:
        return Country::Finland;
    case 0x4D:
        return Country::France;
    case 0x4E:
        return Country::Germany;
    case 0x4F:
        return Country::Greece;
    case 0x50:
        return Country::Hungary;
    case 0x51:
        return Country::Iceland;
    case 0x52:
        return Country::Ireland;
    case 0x53:
        return Country::Italy;
    case 0x54:
        return Country::Latvia;
    case 0x55:
        return Country::Lesotho;
    case 0x56:
        return Country::Liechtenstein;
    case 0x57:
        return Country::Lithuania;
    case 0x58:
        return Country::Luxembourg;
    case 0x59:
        return Country::NorthMacedonia;
    case 0x5A:
        return Country::Malta;
    case 0x5B:
        return Country::Montenegro;
    case 0x5C:
        return Country::Mozambique;
    case 0x5D:
        return Country::Namibia;
    case 0x5E:
        return Country::Netherlands;
    case 0x5F:
        return Country::NewZealand;
    case 0x60:
        return Country::Norway;
    case 0x61:
        return Country::Poland;
    case 0x62:
        return Country::Portugal;
    case 0x63:
        return Country::Romania;
    case 0x64:
        return Country::Russia;
    case 0x65:
        return Country::Serbia;
    case 0x66:
        return Country::Slovakia;
    case 0x67:
        return Country::Slovenia;
    case 0x68:
        return Country::SouthAfrica;
    case 0x69:
        return Country::Spain;
    case 0x6A:
        return Country::Eswatini;
    case 0x6B:
        return Country::Sweden;
    case 0x6C:
        return Country::Switzerland;
    case 0x6D:
        return Country::Turkey;
    case 0x6E:
        return Country::UnitedKingdom;
    case 0x6F:
        return Country::Zambia;
    case 0x70:
        return Country::Zimbabwe;
    case 0x71:
        return Country::Azerbaijan;
    case 0x72:
        return Country::Mauritania;
    case 0x73:
        return Country::Mali;
    case 0x74:
        return Country::Niger;
    case 0x75:
        return Country::Chad;
    case 0x76:
        return Country::Sudan;
    case 0x77:
        return Country::Eritrea;
    case 0x78:
        return Country::Djibouti;
    case 0x79:
        return Country::Somalia;
    case 0x7A:
        return Country::Andorra;
    case 0x7B:
        return Country::Gibraltar;
    case 0x7C:
        return Country::Guernsey;
    case 0x7D:
        return Country::IsleOfMan;
    case 0x7E:
        return Country::Jersey;
    case 0x7F:
        return Country::Monaco;
    case 0x80:
        return Country::Taiwan;
    case 0x81:
        return Country::Cambodia;
    case 0x82:
        return Country::Laos;
    case 0x83:
        return Country::Mongolia;
    case 0x84:
        return Country::Myanmar;
    case 0x85:
        return Country::Nepal;
    case 0x86:
        return Country::Vietnam;
    case 0x87:
        return Country::NorthKorea;
    case 0x88:
        return Country::SouthKorea;
    case 0x89:
        return Country::Bangladesh;
    case 0x8A:
        return Country::Bhutan;
    case 0x8B:
        return Country::Brunei;
    case 0x8C:
        return Country::Maldives;
    case 0x8D:
        return Country::SriLanka;
    case 0x8E:
        return Country::TimorLeste;
    case 0x8F:
        return Country::BritishIndianOceanTerritory;
    case 0x90:
        return Country::HongKong;
    case 0x91:
        return Country::Macao;
    case 0x92:
        return Country::CookIslands;
    case 0x93:
        return Country::Niue;
    case 0x94:
        return Country::NorfolkIsland;
    case 0x95:
        return Country::NorthernMarianaIslands;
    case 0x96:
        return Country::AmericanSamoa;
    case 0x97:
        return Country::Guam;
    case 0x98:
        return Country::Indonesia;
    case 0x99:
        return Country::Singapore;
    case 0x9A:
        return Country::Thailand;
    case 0x9B:
        return Country::Philippines;
    case 0x9C:
        return Country::Malaysia;
    case 0x9D:
        return Country::SaintBarthelemy;
    case 0x9E:
        return Country::SaintMartin;
    case 0x9F:
        return Country::SaintPierreAndMiquelon;
    case 0xA0:
        return Country::China;
    case 0xA1:
        return Country::Afghanistan;
    case 0xA2:
        return Country::Kazakhstan;
    case 0xA3:
        return Country::Kyrgyzstan;
    case 0xA4:
        return Country::Pakistan;
    case 0xA5:
        return Country::Tajikistan;
    case 0xA6:
        return Country::Turkmenistan;
    case 0xA7:
        return Country::Uzbekistan;
    case 0xA8:
        return Country::UAE;
    case 0xA9:
        return Country::India;
    case 0xAA:
        return Country::Egypt;
    case 0xAB:
        return Country::Oman;
    case 0xAC:
        return Country::Qatar;
    case 0xAD:
        return Country::Kuwait;
    case 0xAE:
        return Country::SaudiArabia;
    case 0xAF:
        return Country::Syria;
    case 0xB0:
        return Country::Bahrain;
    case 0xB1:
        return Country::Jordan;
    case 0xB2:
        return Country::Iran;
    case 0xB3:
        return Country::Iraq;
    case 0xB4:
        return Country::Israel;
    case 0xB5:
        return Country::Lebanon;
    case 0xB6:
        return Country::Palestine;
    case 0xB7:
        return Country::Yemen;
    case 0xB8:
        return Country::SanMarino;
    case 0xB9:
        return Country::VaticanCity;
    case 0xBA:
        return Country::Bermuda;
    case 0xBB:
        return Country::FrenchPolynesia;
    case 0xBC:
        return Country::Reunion;
    case 0xBD:
        return Country::Mayotte;
    case 0xBE:
        return Country::NewCaledonia;
    case 0xBF:
        return Country::WallisAndFutuna;
    case 0xC0:
        return Country::Nigeria;
    case 0xC1:
        return Country::Angola;
    case 0xC2:
        return Country::Ghana;
    case 0xC3:
        return Country::Togo;
    case 0xC4:
        return Country::Benin;
    case 0xC5:
        return Country::BurkinaFaso;
    case 0xC6:
        return Country::IvoryCoast;
    case 0xC7:
        return Country::Liberia;
    case 0xC8:
        return Country::SierraLeone;
    case 0xC9:
        return Country::Guinea;
    case 0xCA:
        return Country::GuineaBissau;
    case 0xCB:
        return Country::Senegal;
    case 0xCC:
        return Country::TheGambia;
    case 0xCD:
        return Country::CapeVerde;
    case 0xCE:
        return Country::SaintHelenaAscensionAndTristanDaCunha;
    case 0xCF:
        return Country::Moldova;
    case 0xD0:
        return Country::Ukraine;
    case 0xD1:
        return Country::Cameroon;
    case 0xD2:
        return Country::CentralAfricanRepublic;
    case 0xD3:
        return Country::DemocraticRepublicOfTheCongo;
    case 0xD4:
        return Country::RepublicOfTheCongo;
    case 0xD5:
        return Country::EquatorialGuinea;
    case 0xD6:
        return Country::Gabon;
    case 0xD7:
        return Country::SaoTomeAndPrincipe;
    case 0xD8:
        return Country::Algeria;
    case 0xD9:
        return Country::Ethiopia;
    case 0xDA:
        return Country::Libya;
    case 0xDB:
        return Country::Morocco;
    case 0xDC:
        return Country::SouthSudan;
    case 0xDD:
        return Country::Tunisia;
    case 0xDE:
        return Country::SahrawiArabDemocraticRepublic;
    case 0xDF:
        return Country::Somaliland;
    case 0xE0:
        return Country::Burundi;
    case 0xE1:
        return Country::Comoros;
    case 0xE2:
        return Country::Kenya;
    case 0xE3:
        return Country::Madagascar;
    case 0xE4:
        return Country::Malawi;
    case 0xE5:
        return Country::Mauritius;
    case 0xE6:
        return Country::Rwanda;
    case 0xE7:
        return Country::Seychelles;
    case 0xE8:
        return Country::Tanzania;
    case 0xE9:
        return Country::Uganda;
    case 0xEA:
        return Country::FrenchSouthernAndAntarcticLands;
    case 0xEB:
        return Country::PitcairnIslands;
    case 0xEC:
        return Country::BritishAntarcticTerritory;
    case 0xED:
        return Country::SouthGeorgiaAndTheSouthSandwichIslands;
    case 0xEE:
        return Country::FederatedStatesOfMicronesia;
    case 0xEF:
        return Country::Fiji;
    case 0xF0:
        return Country::Kiribati;
    case 0xF1:
        return Country::MarshallIslands;
    case 0xF2:
        return Country::Nauru;
    case 0xF3:
        return Country::Palau;
    case 0xF4:
        return Country::PapuaNewGuinea;
    case 0xF5:
        return Country::Samoa;
    case 0xF6:
        return Country::SolomonIslands;
    case 0xF7:
        return Country::Tokelau;
    case 0xF8:
        return Country::Tonga;
    case 0xF9:
        return Country::Tuvalu;
    case 0xFA:
        return Country::Vanuatu;
    case 0xFB:
        return Country::ChristmasIsland;
    case 0xFC:
        return Country::CocosKeelingIslands;
    case 0xFD:
        return Country::PuertoRico;
    case 0xFE:
        return Country::Greenland;
    case 0xFF:
        return Country::NotSet;
    default:
        return CountryError::NonexistentCountry;
    }
}

/// @brief Returns the display name of the given country.
[[nodiscard]] constexpr std::string_view toString(const Country country) {
    return detail::kCountryNames[static_cast<std::size_t>(country)];
}

inline std::ostream &operator<<(std::ostream &out, const Country country) {
    return out << toString(country);
}

} // namespace rkg::header::location

#endif // RKG_COUNTRY_HPP
