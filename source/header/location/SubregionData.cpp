#include "SubregionData.hpp"

namespace rkg::header::location::detail {

const std::array<SubregionEntry, 3618> kSubregionEntries{{
        {0x01, "Japan"},                                                 // Default
        {0x02, "Tokyo"},                                                 // Tokyo
        {0x03, "Hokkaido"},                                              // Hokkaido
        {0x04, "Aomori"},                                                // Aomori
        {0x05, "Iwate"},                                                 // Iwate
        {0x06, "Miyagi"},                                                // Miyagi
        {0x07, "Akita"},                                                 // Akita
        {0x08, "Yamagata"},                                              // Yamagata
        {0x09, "Fukushima"},                                             // Fukushima
        {0x0A, "Ibaraki"},                                               // Ibaraki
        {0x0B, "Tochigi"},                                               // Tochigi
        {0x0C, "Gunma"},                                                 // Gunma
        {0x0D, "Saitama"},                                               // Saitama
        {0x0E, "Chiba"},                                                 // Chiba
        {0x0F, "Kanagawa"},                                              // Kanagawa
        {0x10, "Toyama"},                                                // Toyama
        {0x11, "Ishikawa"},                                              // Ishikawa
        {0x12, "Fukui"},                                                 // Fukui
        {0x13, "Yamanashi"},                                             // Yamanashi
        {0x14, "Nagano"},                                                // Nagano
        {0x15, "Niigata"},                                               // Niigata
        {0x16, "Gifu"},                                                  // Gifu
        {0x17, "Shizuoka"},                                              // Shizuoka
        {0x18, "Aichi"},                                                 // Aichi
        {0x19, "Mie"},                                                   // Mie
        {0x1A, "Shiga"},                                                 // Shiga
        {0x1B, "Kyoto"},                                                 // Kyoto
        {0x1C, "Osaka"},                                                 // Osaka
        {0x1D, "Hyogo"},                                                 // Hyogo
        {0x1E, "Nara"},                                                  // Nara
        {0x1F, "Wakayama"},                                              // Wakayama
        {0x20, "Tottori"},                                               // Tottori
        {0x21, "Shimane"},                                               // Shimane
        {0x22, "Okayama"},                                               // Okayama
        {0x23, "Hiroshima"},                                             // Hiroshima
        {0x24, "Yamaguchi"},                                             // Yamaguchi
        {0x25, "Tokushima"},                                             // Tokushima
        {0x26, "Kagawa"},                                                // Kagawa
        {0x27, "Ehime"},                                                 // Ehime
        {0x28, "Kochi"},                                                 // Kochi
        {0x29, "Fukuoka"},                                               // Fukuoka
        {0x2A, "Saga"},                                                  // Saga
        {0x2B, "Nagasaki"},                                              // Nagasaki
        {0x2C, "Kumamoto"},                                              // Kumamoto
        {0x2D, "Oita"},                                                  // Oita
        {0x2E, "Miyazaki"},                                              // Miyazaki
        {0x2F, "Kagoshima"},                                             // Kagoshima
        {0x30, "Okinawa"},                                               // Okinawa
        {0x01, "Antarctica"},                                            // Default
        {0x02, "Queen Maud Land"},                                       // QueenMaudLand
        {0x03, "Adélie Land"},                                           // AdelieLand
        {0x04, "Coats Land"},                                            // CoatsLand
        {0x05, "Ellsworth Land"},                                        // EllsworthLand
        {0x06, "Enderby Land"},                                          // EnderbyLand
        {0x07, "George V Land"},                                         // GeorgeVLand
        {0x08, "Graham Land"},                                           // GrahamLand
        {0x09, "Kemp Land"},                                             // KempLand
        {0x0A, "King Edward VII Land"},                                  // KingEdwardVIILand
        {0x0B, "Mac. Robertson Land"},                                   // MacRobertsonLand
        {0x0C, "Marie Byrd Land"},                                       // MarieByrdLand
        {0x0D, "Oates Land"},                                            // OatesLand
        {0x0E, "Palmer Land"},                                           // PalmerLand
        {0x0F, "Princess Elizabeth Land"},                               // PrincessElizabethLand
        {0x10, "Queen Mary Land"},                                       // QueenMaryLand
        {0x11, "Victoria Land"},                                         // VictoriaLand
        {0x12, "Wilhelm II Land"},                                       // WilhelmIILand
        {0x13, "Wilkes Land"},                                           // WilkesLand
        {0x01, "Bonaire"},                                               // Bonaire
        {0x01, "Caribbean Netherlands"},                                 // Default
        {0x02, "Bonaire"},                                               // Bonaire
        {0x03, "Saba"},                                                  // Saba
        {0x04, "Sint Eustatius"},                                        // SintEustatius
        {0x01, "Falkland Islands"},                                      // Default
        {0x02, "East Falkland"},                                         // EastFalkland
        {0x03, "West Falkland"},                                         // WestFalkland
        {0x01, "Saba"},                                                  // Saba
        {0x01, "Scotland"},                                              // Default
        {0x02, "Edinburgh"},                                             // Edinburgh
        {0x03, "Aberdeen"},                                              // Aberdeen
        {0x04, "Aberdeenshire"},                                         // Aberdeenshire
        {0x05, "Angus"},                                                 // Angus
        {0x06, "Argyll and Bute"},                                       // ArgyllAndBute
        {0x07, "Clackmannanshire"},                                      // Clackmannanshire
        {0x08, "Dumfries and Galloway"},                                 // DumfriesAndGalloway
        {0x09, "Dundee"},                                                // Dundee
        {0x0A, "East Ayrshire"},                                         // EastAyrshire
        {0x0B, "East Dunbartonshire"},                                   // EastDunbartonshire
        {0x0C, "East Lothian"},                                          // EastLothian
        {0x0D, "East Renfrewshire"},                                     // EastRenfrewshire
        {0x0E, "Falkirk"},                                               // Falkirk
        {0x0F, "Fife"},                                                  // Fife
        {0x10, "Glasgow"},                                               // Glasgow
        {0x11, "Highland"},                                              // Highland
        {0x12, "Inverclyde"},                                            // Inverclyde
        {0x13, "Midlothian"},                                            // Midlothian
        {0x14, "Moray"},                                                 // Moray
        {0x15, "Na h-Eileanan Siar"},                                    // NaHEileananSiar
        {0x16, "North Ayrshire"},                                        // NorthAyrshire
        {0x17, "North Lanarkshire"},                                     // NorthLanarkshire
        {0x18, "Orkney Islands"},                                        // OrkneyIslands
        {0x18, "Orkney"},                                                // Orkney
        {0x19, "Perth and Kinross"},                                     // PerthAndKinross
        {0x1A, "Renfrewshire"},                                          // Renfrewshire
        {0x1B, "Scottish Borders"},                                      // ScottishBorders
        {0x1C, "Shetland Islands"},                                      // ShetlandIslands
        {0x1C, "Shetland"},                                              // Shetland
        {0x1D, "South Ayrshire"},                                        // SouthAyrshire
        {0x1E, "South Lanarkshire"},                                     // SouthLanarkshire
        {0x1F, "Stirling"},                                              // Stirling
        {0x20, "West Dunbartonshire"},                                   // WestDunbartonshire
        {0x21, "West Lothian"},                                          // WestLothian
        {0x01, "Sint Eustatius"},                                        // SintEustatius
        {0x01, "Wales"},                                                 // Default
        {0x02, "Cardiff"},                                               // Cardiff
        {0x03, "Anglesey"},                                              // Anglesey
        {0x04, "Blaenau Gwent"},                                         // BlaenauGwent
        {0x05, "Bridgend"},                                              // Bridgend
        {0x06, "Caerphilly"},                                            // Caerphilly
        {0x07, "Carmarthenshire"},                                       // Carmarthenshire
        {0x08, "Ceredigion"},                                            // Ceredigion
        {0x09, "Conwy"},                                                 // Conwy
        {0x0A, "Denbighshire"},                                          // Denbighshire
        {0x0B, "Flintshire"},                                            // Flintshire
        {0x0C, "Gwynedd"},                                               // Gwynedd
        {0x0D, "Merthyr Tydfil"},                                        // MerthyrTydfil
        {0x0E, "Monmouthshire"},                                         // Monmouthshire
        {0x0F, "Neath Port Talbot"},                                     // NeathPortTalbot
        {0x10, "Newport"},                                               // Newport
        {0x11, "Pembrokeshire"},                                         // Pembrokeshire
        {0x12, "Powys"},                                                 // Powys
        {0x13, "Rhondda Cynon Taf"},                                     // RhonddaCynonTaf
        {0x14, "Swansea"},                                               // Swansea
        {0x15, "Torfaen"},                                               // Torfaen
        {0x16, "Vale of Glamorgan"},                                     // ValeOfGlamorgan
        {0x17, "Wrexham"},                                               // Wrexham
        {0x01, "Sint Maarten"},                                          // SintMaarten
        {0x01, "Anguilla"},                                              // Anguilla
        {0x01, "Antigua and Barbuda"},                                   // Default
        {0x02, "Saint John"},                                            // SaintJohn
        {0x03, "Barbuda"},                                               // Barbuda
        {0x04, "Saint George"},                                          // SaintGeorge
        {0x05, "Saint Mary"},                                            // SaintMary
        {0x06, "Saint Paul"},                                            // SaintPaul
        {0x07, "Saint Peter"},                                           // SaintPeter
        {0x08, "Saint Philip"},                                          // SaintPhilip
        {0x01, "Argentina"},                                             // Default
        {0x02, "Distrito Federal"},                                      // DistritoFederal
        {0x03, "Buenos Aires"},                                          // BuenosAires
        {0x04, "Catamarca"},                                             // Catamarca
        {0x05, "Chaco"},                                                 // Chaco
        {0x06, "Chubut"},                                                // Chubut
        {0x07, "Córdoba"},                                               // Cordoba
        {0x08, "Corrientes"},                                            // Corrientes
        {0x09, "Entre Ríos"},                                            // EntreRios
        {0x0A, "Formosa"},                                               // Formosa
        {0x0B, "Jujuy"},                                                 // Jujuy
        {0x0C, "La Pampa"},                                              // LaPampa
        {0x0D, "La Rioja"},                                              // LaRioja
        {0x0E, "Mendoza"},                                               // Mendoza
        {0x0F, "Misiones"},                                              // Misiones
        {0x10, "Neuquén"},                                               // Neuquen
        {0x11, "Río Negro"},                                             // RioNegro
        {0x12, "Salta"},                                                 // Salta
        {0x13, "San Juan"},                                              // SanJuan
        {0x14, "San Luis"},                                              // SanLuis
        {0x15, "Santa Cruz"},                                            // SantaCruz
        {0x16, "Santa Fe"},                                              // SantaFe
        {0x17, "Santiago del Estero"},                                   // SantiagoDelEstero
        {0x18, "Tierra del Fuego, Antártida e Islas del Atlántico Sur"}, // TierraDelFuegoAntartidaEIslasDelAtlanticoSur
        {0x19, "Tucumán"},                                               // Tucuman
        {0x01, "Aruba"},                                                 // Aruba
        {0x01, "Bahamas"},                                               // Bahamas
        {0x01, "Barbados"},                                              // Barbados
        {0x01, "Belize"},                                                // Default
        {0x02, "Cayo"},                                                  // Cayo
        {0x03, "Belize"},                                                // Belize
        {0x04, "Corozal"},                                               // Corozal
        {0x05, "Orange Walk"},                                           // OrangeWalk
        {0x06, "Stann Creek"},                                           // StannCreek
        {0x07, "Toledo"},                                                // Toledo
        {0x01, "Bolivia"},                                               // Default
        {0x02, "La Paz"},                                                // LaPaz
        {0x03, "Chuquisaca"},                                            // Chuquisaca
        {0x04, "Cochabamba"},                                            // Cochabamba
        {0x05, "El Beni"},                                               // ElBeni
        {0x06, "Oruro"},                                                 // Oruro
        {0x07, "Pando"},                                                 // Pando
        {0x08, "Potosí"},                                                // Potosi
        {0x09, "Santa Cruz"},                                            // SantaCruz
        {0x0A, "Tarija"},                                                // Tarija
        {0x01, "Brazil"},                                                // Default
        {0x02, "Distrito Federal"},                                      // DistritoFederal
        {0x03, "Acre"},                                                  // Acre
        {0x04, "Alagoas"},                                               // Alagoas
        {0x05, "Amapá"},                                                 // Amapa
        {0x06, "Amazonas"},                                              // Amazonas
        {0x07, "Bahia"},                                                 // Bahia
        {0x08, "Ceará"},                                                 // Ceara
        {0x09, "Espírito Santo"},                                        // EspiritoSanto
        {0x0A, "Mato Grosso do Sul"},                                    // MatoGrossoDoSul
        {0x0B, "Maranhão"},                                              // Maranhao
        {0x0C, "Mato Grosso"},                                           // MatoGrosso
        {0x0D, "Minas Gerais"},                                          // MinasGerais
        {0x0E, "Pará"},                                                  // Para
        {0x0F, "Paraíba"},                                               // Paraiba
        {0x10, "Paraná"},                                                // Parana
        {0x11, "Piauí"},                                                 // Piaui
        {0x12, "Rio de Janeiro"},                                        // RioDeJaneiro
        {0x13, "Rio Grande do Norte"},                                   // RioGrandeDoNorte
        {0x14, "Rio Grande do Sul"},                                     // RioGrandeDoSul
        {0x15, "Rondônia"},                                              // Rondonia
        {0x16, "Roraima"},                                               // Roraima
        {0x17, "Santa Catarina"},                                        // SantaCatarina
        {0x18, "São Paulo"},                                             // SaoPaulo
        {0x19, "Sergipe"},                                               // Sergipe
        {0x1A, "Goiás"},                                                 // Goias
        {0x1B, "Pernambuco"},                                            // Pernambuco
        {0x1C, "Tocantins"},                                             // Tocantins
        {0x01, "British Virgin Islands"},                                // Default
        {0x02, "Tortola"},                                               // Tortola
        {0x03, "Anegada"},                                               // Anegada
        {0x04, "Jost Van Dyke"},                                         // JostVanDyke
        {0x05, "Virgin Gorda"},                                          // VirginGorda
        {0x06, "Other"},                                                 // Other
        {0x01, "Canada"},                                                // Default
        {0x02, "Ontario"},                                               // Ontario
        {0x03, "Alberta"},                                               // Alberta
        {0x04, "British Columbia"},                                      // BritishColumbia
        {0x05, "Manitoba"},                                              // Manitoba
        {0x06, "New Brunswick"},                                         // NewBrunswick
        {0x07, "Newfoundland"},                                          // Newfoundland
        {0x08, "Nova Scotia"},                                           // NovaScotia
        {0x09, "Prince Edward Island"},                                  // PrinceEdwardIsland
        {0x0A, "Quebec"},                                                // Quebec
        {0x0B, "Saskatchewan"},                                          // Saskatchewan
        {0x0C, "Yukon"},                                                 // Yukon
        {0x0D, "Northwest Territories"},                                 // NorthwestTerritories
        {0x0E, "Nunavut"},                                               // Nunavut
        {0x01, "Cayman Islands"},                                        // Default
        {0x02, "Grand Cayman"},                                          // GrandCayman
        {0x03, "Cayman Brac"},                                           // CaymanBrac
        {0x04, "Little Cayman"},                                         // LittleCayman
        {0x01, "Chile"},                                                 // Default
        {0x02, "Región Metropolitana"},                                  // RegionMetropolitana
        {0x03, "Valparaíso"},                                            // Valparaiso
        {0x04, "Aisén del General Carlos Ibáñez del Campo"}, // AisenDelGeneralCarlosIbanezDelCampo
        {0x05, "Antofagasta"},                               // Antofagasta
        {0x06, "Araucanía"},                                 // Araucania
        {0x07, "Atacama"},                                   // Atacama
        {0x08, "Bío-Bío"},                                   // BioBio
        {0x09, "Coquimbo"},                                  // Coquimbo
        {0x0A, "Libertador General Bernardo O'Higgins"},     // LibertadorGeneralBernardoOHiggins
        {0x0B, "Los Lagos"},                                 // LosLagos
        {0x0C, "Magallanes y Antártica Chilena"},            // MagallanesYAntarticaChilena
        {0x0D, "Maule"},                                     // Maule
        {0x0E, "Tarapacá"},                                  // Tarapaca
        {0x01, "Colombia"},                                  // Default
        {0x02, "Distrito Capital"},                          // DistritoCapital
        {0x03, "Cundinamarca"},                              // Cundinamarca
        {0x04, "Amazonas"},                                  // Amazonas
        {0x05, "Antioquia"},                                 // Antioquia
        {0x06, "Arauca"},                                    // Arauca
        {0x07, "Atlántico"},                                 // Atlantico
        {0x08, "Bolívar"},                                   // Bolivar
        {0x09, "Boyacá"},                                    // Boyaca
        {0x0A, "Caldas"},                                    // Caldas
        {0x0B, "Caquetá"},                                   // Caqueta
        {0x0C, "Cauca"},                                     // Cauca
        {0x0D, "Cesar"},                                     // Cesar
        {0x0E, "Chocó"},                                     // Choco
        {0x0F, "Córdoba"},                                   // Cordoba
        {0x10, "Guaviare"},                                  // Guaviare
        {0x11, "Guainía"},                                   // Guainia
        {0x12, "Huila"},                                     // Huila
        {0x13, "La Guajira"},                                // LaGuajira
        {0x14, "Magdalena"},                                 // Magdalena
        {0x15, "Meta"},                                      // Meta
        {0x16, "Nariño"},                                    // Narino
        {0x17, "Norte de Santander"},                        // NorteDeSantander
        {0x18, "Putumayo"},                                  // Putumayo
        {0x19, "Quindío"},                                   // Quindio
        {0x1A, "Risaralda"},                                 // Risaralda
        {0x1B, "Archipiélago de San Andrés, Providencia y Santa Catalina"}, // ArchipielagoDeSanAndresProvidenciaYSantaCatalina
        {0x1C, "Santander"},                                                // Santander
        {0x1D, "Sucre"},                                                    // Sucre
        {0x1E, "Tolima"},                                                   // Tolima
        {0x1F, "Valle del Cauca"},                                          // ValleDelCauca
        {0x20, "Vaupés"},                                                   // Vaupes
        {0x21, "Vichada"},                                                  // Vichada
        {0x22, "Casanare"},                                                 // Casanare
        {0x01, "Costa Rica"},                                               // Default
        {0x02, "San José"},                                                 // SanJose
        {0x03, "Alajuela"},                                                 // Alajuela
        {0x04, "Cartago"},                                                  // Cartago
        {0x05, "Guanacaste"},                                               // Guanacaste
        {0x06, "Heredia"},                                                  // Heredia
        {0x07, "Limón"},                                                    // Limon
        {0x08, "Puntarenas"},                                               // Puntarenas
        {0x01, "Dominica"},                                                 // Dominica
        {0x01, "Dominican Republic"},                                       // Default
        {0x02, "Distrito Nacional"},                                        // DistritoNacional
        {0x03, "Azua"},                                                     // Azua
        {0x04, "Baoruco"},                                                  // Baoruco
        {0x05, "Barahona"},                                                 // Barahona
        {0x06, "Dajabón"},                                                  // Dajabon
        {0x07, "Duarte"},                                                   // Duarte
        {0x08, "Espaillat"},                                                // Espaillat
        {0x09, "Independencia"},                                            // Independencia
        {0x0A, "La Altagracia"},                                            // LaAltagracia
        {0x0B, "Elías Piña"},                                               // EliasPina
        {0x0C, "La Romana"},                                                // LaRomana
        {0x0D, "María Trinidad Sánchez"},                                   // MariaTrinidadSanchez
        {0x0E, "Monte Cristi"},                                             // MonteCristi
        {0x0F, "Pedernales"},                                               // Pedernales
        {0x10, "Peravia"},                                                  // Peravia
        {0x11, "Puerto Plata"},                                             // PuertoPlata
        {0x12, "Salcedo"},                                                  // Salcedo
        {0x13, "Samaná"},                                                   // Samana
        {0x14, "Sánchez Ramírez"},                                          // SanchezRamirez
        {0x15, "San Juan"},                                                 // SanJuan
        {0x16, "San Pedro de Macorís"},                                     // SanPedroDeMacoris
        {0x17, "Santiago"},                                                 // Santiago
        {0x18, "Santiago Rodríguez"},                                       // SantiagoRodriguez
        {0x19, "Valverde"},                                                 // Valverde
        {0x1A, "El Seíbo"},                                                 // ElSeibo
        {0x1B, "Hato Mayor"},                                               // HatoMayor
        {0x1C, "La Vega"},                                                  // LaVega
        {0x1D, "Monseñor Nouel"},                                           // MonsenorNouel
        {0x1E, "Monte Plata"},                                              // MontePlata
        {0x1F, "San Cristóbal"},                                            // SanCristobal
        {0x01, "Ecuador"},                                                  // Default
        {0x02, "Pichincha"},                                                // Pichincha
        {0x03, "Galápagos"},                                                // Galapagos
        {0x04, "Azuay"},                                                    // Azuay
        {0x05, "Bolívar"},                                                  // Bolivar
        {0x06, "Cañar"},                                                    // Canar
        {0x07, "Carchi"},                                                   // Carchi
        {0x08, "Chimborazo"},                                               // Chimborazo
        {0x09, "Cotopaxi"},                                                 // Cotopaxi
        {0x0A, "El Oro"},                                                   // ElOro
        {0x0B, "Esmeraldas"},                                               // Esmeraldas
        {0x0C, "Guayas"},                                                   // Guayas
        {0x0D, "Imbabura"},                                                 // Imbabura
        {0x0E, "Loja"},                                                     // Loja
        {0x0F, "Los Ríos"},                                                 // LosRios
        {0x10, "Manabí"},                                                   // Manabi
        {0x11, "Morona-Santiago"},                                          // MoronaSantiago
        {0x12, "Pastaza"},                                                  // Pastaza
        {0x13, "Tungurahua"},                                               // Tungurahua
        {0x14, "Zamora-Chinchipe"},                                         // ZamoraChinchipe
        {0x15, "Sucumbios"},                                                // Sucumbios
        {0x16, "Napo"},                                                     // Napo
        {0x17, "Orellana"},                                                 // Orellana
        {0x01, "El Salvador"},                                              // Default
        {0x02, "San Salvador"},                                             // SanSalvador
        {0x03, "Ahuachapán"},                                               // Ahuachapan
        {0x04, "Cabañas"},                                                  // Cabanas
        {0x05, "Chalatenango"},                                             // Chalatenango
        {0x06, "Cuscatlán"},                                                // Cuscatlan
        {0x07, "La Libertad"},                                              // LaLibertad
        {0x08, "La Paz"},                                                   // LaPaz
        {0x09, "La Unión"},                                                 // LaUnion
        {0x0A, "Morazán"},                                                  // Morazan
        {0x0B, "San Miguel"},                                               // SanMiguel
        {0x0C, "Santa Ana"},                                                // SantaAna
        {0x0D, "San Vicente"},                                              // SanVicente
        {0x0E, "Sonsonate"},                                                // Sonsonate
        {0x0F, "Usulután"},                                                 // Usulutan
        {0x01, "French Guiana"},                                            // Default
        {0x02, "Arrondissement of Cayenne"},                 // ArrondissementOfCayenne
        {0x03, "Arrondissement of Saint-Laurent-du-Maroni"}, // ArrondissementOfSaintLaurentDuMaroni
        {0x01, "Grenada"},                                   // Grenada
        {0x01, "Guadeloupe"},                                // Guadeloupe
        {0x01, "Guatemala"},                                 // Default
        {0x02, "Guatemala"},                                 // Guatemala
        {0x03, "Alta Verapaz"},                              // AltaVerapaz
        {0x04, "Baja Verapaz"},                              // BajaVerapaz
        {0x05, "Chimaltenango"},                             // Chimaltenango
        {0x06, "Chiquimula"},                                // Chiquimula
        {0x07, "El Progreso"},                               // ElProgreso
        {0x08, "Escuintla"},                                 // Escuintla
        {0x09, "Huehuetenango"},                             // Huehuetenango
        {0x0A, "Izabal"},                                    // Izabal
        {0x0B, "Jalapa"},                                    // Jalapa
        {0x0C, "Jutiapa"},                                   // Jutiapa
        {0x0D, "Petén"},                                     // Peten
        {0x0E, "Quetzaltenango"},                            // Quetzaltenango
        {0x0F, "Quiché"},                                    // Quiche
        {0x10, "Retalhuleu"},                                // Retalhuleu
        {0x11, "Sacatepéquez"},                              // Sacatepequez
        {0x12, "San Marcos"},                                // SanMarcos
        {0x13, "Santa Rosa"},                                // SantaRosa
        {0x14, "Sololá"},                                    // Solola
        {0x15, "Suchitepéquez"},                             // Suchitepequez
        {0x16, "Totonicapán"},                               // Totonicapan
        {0x17, "Zacapa"},                                    // Zacapa
        {0x01, "Guyana"},                                    // Default
        {0x02, "Demerara-Mahaica"},                          // DemeraraMahaica
        {0x03, "Barima-Waini"},                              // BarimaWaini
        {0x04, "Cuyuni-Mazaruni"},                           // CuyuniMazaruni
        {0x05, "East Berbice-Corentyne"},                    // EastBerbiceCorentyne
        {0x06, "Essequibo Islands-West Demerara"},           // EssequiboIslandsWestDemerara
        {0x07, "Mahaica-Berbice"},                           // MahaicaBerbice
        {0x08, "Pomeroon-Supenaam"},                         // PomeroonSupenaam
        {0x09, "Potaro-Siparuni"},                           // PotaroSiparuni
        {0x0A, "Upper Demerara-Berbice"},                    // UpperDemeraraBerbice
        {0x0B, "Upper Takutu-Upper Essequibo"},              // UpperTakutuUpperEssequibo
        {0x01, "Haiti"},                                     // Default
        {0x02, "Ouest"},                                     // Ouest
        {0x03, "Nord-Ouest"},                                // NordOuest
        {0x04, "Artibonite"},                                // Artibonite
        {0x05, "Centre"},                                    // Centre
        {0x06, "Grand'Anse"},                                // GrandAnse
        {0x07, "Nord"},                                      // Nord
        {0x08, "Nord-Est"},                                  // NordEst
        {0x09, "Sud"},                                       // Sud
        {0x0A, "Sud-Est"},                                   // SudEst
        {0x01, "Honduras"},                                  // Default
        {0x02, "Francisco Morazán"},                         // FranciscoMorazan
        {0x03, "Atlántida"},                                 // Atlantida
        {0x04, "Choluteca"},                                 // Choluteca
        {0x05, "Colón"},                                     // Colon
        {0x06, "Comayagua"},                                 // Comayagua
        {0x07, "Copán"},                                     // Copan
        {0x08, "Cortés"},                                    // Cortes
        {0x09, "El Paraíso"},                                // ElParaiso
        {0x0A, "Gracias a Dios"},                            // GraciasADios
        {0x0B, "Intibucá"},                                  // Intibuca
        {0x0C, "Islas de la Bahía"},                         // IslasDeLaBahia
        {0x0D, "La Paz"},                                    // LaPaz
        {0x0E, "Lempira"},                                   // Lempira
        {0x0F, "Ocotepeque"},                                // Ocotepeque
        {0x10, "Olancho"},                                   // Olancho
        {0x11, "Santa Bárbara"},                             // SantaBarbara
        {0x12, "Valle"},                                     // Valle
        {0x13, "Yoro"},                                      // Yoro
        {0x01, "Jamaica"},                                   // Default
        {0x02, "Saint Thomas"},                              // SaintThomas
        {0x03, "Clarendon"},                                 // Clarendon
        {0x04, "Hanover"},                                   // Hanover
        {0x05, "Manchester"},                                // Manchester
        {0x06, "Portland"},                                  // Portland
        {0x07, "Saint Andrew"},                              // SaintAndrew
        {0x08, "Saint Ann"},                                 // SaintAnn
        {0x09, "Saint Catherine"},                           // SaintCatherine
        {0x0A, "Saint Elizabeth"},                           // SaintElizabeth
        {0x0B, "Saint James"},                               // SaintJames
        {0x0C, "Saint Mary"},                                // SaintMary
        {0x0D, "Trelawny"},                                  // Trelawny
        {0x0E, "Westmoreland"},                              // Westmoreland
        {0x0F, "Kingston-Saint John"},                       // KingstonSaintJohn
        {0x01, "Martinique"},                                // Martinique
        {0x01, "Mexico"},                                    // Default
        {0x02, "Distrito Federal"},                          // DistritoFederal
        {0x03, "Aguascalientes"},                            // Aguascalientes
        {0x04, "Baja California"},                           // BajaCalifornia
        {0x05, "Baja California Sur"},                       // BajaCaliforniaSur
        {0x06, "Campeche"},                                  // Campeche
        {0x07, "Chiapas"},                                   // Chiapas
        {0x08, "Chihuahua"},                                 // Chihuahua
        {0x09, "Coahuila de Zaragoza"},                      // CoahuilaDeZaragoza
        {0x0A, "Colima"},                                    // Colima
        {0x0B, "Durango"},                                   // Durango
        {0x0C, "Guanajuato"},                                // Guanajuato
        {0x0D, "Guerrero"},                                  // Guerrero
        {0x0E, "Hidalgo"},                                   // Hidalgo
        {0x0F, "Jalisco"},                                   // Jalisco
        {0x10, "México"},                                    // Mexico
        {0x11, "Michoacán de Ocampo"},                       // MichoacanDeOcampo
        {0x12, "Morelos"},                                   // Morelos
        {0x13, "Nayarit"},                                   // Nayarit
        {0x14, "Nuevo León"},                                // NuevoLeon
        {0x15, "Oaxaca"},                                    // Oaxaca
        {0x16, "Puebla"},                                    // Puebla
        {0x17, "Querétaro de Arteaga"},                      // QueretaroDeArteaga
        {0x18, "Quintana Roo"},                              // QuintanaRoo
        {0x19, "San Luis Potosí"},                           // SanLuisPotosi
        {0x1A, "Sinaloa"},                                   // Sinaloa
        {0x1B, "Sonora"},                                    // Sonora
        {0x1C, "Tabasco"},                                   // Tabasco
        {0x1D, "Tamaulipas"},                                // Tamaulipas
        {0x1E, "Tlaxcala"},                                  // Tlaxcala
        {0x1F, "Veracruz-Llave"},                            // VeracruzLlave
        {0x20, "Yucatán"},                                   // Yucatan
        {0x21, "Zacatecas"},                                 // Zacatecas
        {0x01, "Montserrat"},                                // Montserrat
        {0x01, "Curaçao"},                                   // Curacao
        {0x01, "Nicaragua"},                                 // Default
        {0x02, "Managua"},                                   // Managua
        {0x03, "Boaco"},                                     // Boaco
        {0x04, "Carazo"},                                    // Carazo
        {0x05, "Chinandega"},                                // Chinandega
        {0x06, "Chontales"},                                 // Chontales
        {0x07, "Estelí"},                                    // Esteli
        {0x08, "Granada"},                                   // Granada
        {0x09, "Jinotega"},                                  // Jinotega
        {0x0A, "León"},                                      // Leon
        {0x0B, "Madriz"},                                    // Madriz
        {0x0C, "Masaya"},                                    // Masaya
        {0x0D, "Matagalpa"},                                 // Matagalpa
        {0x0E, "Nueva Segovia"},                             // NuevaSegovia
        {0x0F, "Río San Juan"},                              // RioSanJuan
        {0x10, "Rivas"},                                     // Rivas
        {0x11, "Atlántico Norte"},                           // AtlanticoNorte
        {0x12, "Atlántico Sur"},                             // AtlanticoSur
        {0x01, "Panama"},                                    // Default
        {0x02, "Panamá"},                                    // Panama
        {0x03, "Bocas del Toro"},                            // BocasDelToro
        {0x04, "Chiriquí"},                                  // Chiriqui
        {0x05, "Coclé"},                                     // Cocle
        {0x06, "Colón"},                                     // Colon
        {0x07, "Darién"},                                    // Darien
        {0x08, "Herrera"},                                   // Herrera
        {0x09, "Los Santos"},                                // LosSantos
        {0x0A, "San Blas"},                                  // SanBlas
        {0x0B, "Veraguas"},                                  // Veraguas
        {0x01, "Paraguay"},                                  // Default
        {0x02, "Central"},                                   // Central
        {0x03, "Alto Paraná"},                               // AltoParana
        {0x04, "Amambay"},                                   // Amambay
        {0x05, "Caaguazú"},                                  // Caaguazu
        {0x06, "Caazapá"},                                   // Caazapa
        {0x07, "Concepción"},                                // Concepcion
        {0x08, "Cordillera"},                                // Cordillera
        {0x09, "Guairá"},                                    // Guaira
        {0x0A, "Itapúa"},                                    // Itapua
        {0x0B, "Misiones"},                                  // Misiones
        {0x0C, "Ñeembucú"},                                  // Neembucu
        {0x0D, "Paraguarí"},                                 // Paraguari
        {0x0E, "Presidente Hayes"},                          // PresidenteHayes
        {0x0F, "San Pedro"},                                 // SanPedro
        {0x10, "Canindeyú"},                                 // Canindeyu
        {0x11, "Asunción"},                                  // Asuncion
        {0x12, "Alto Paraguay"},                             // AltoParaguay
        {0x13, "Boquerón"},                                  // Boqueron
        {0x01, "Peru"},                                      // Default
        {0x02, "Lima"},                                      // Lima
        {0x03, "Amazonas"},                                  // Amazonas
        {0x04, "Ancash"},                                    // Ancash
        {0x05, "Apurímac"},                                  // Apurimac
        {0x06, "Arequipa"},                                  // Arequipa
        {0x07, "Ayacucho"},                                  // Ayacucho
        {0x08, "Cajamarca"},                                 // Cajamarca
        {0x09, "Callao"},                                    // Callao
        {0x0A, "Cuzco"},                                     // Cuzco
        {0x0B, "Huancavelica"},                              // Huancavelica
        {0x0C, "Huánuco"},                                   // Huanuco
        {0x0D, "Ica"},                                       // Ica
        {0x0E, "Junín"},                                     // Junin
        {0x0F, "La Libertad"},                               // LaLibertad
        {0x10, "Lambayeque"},                                // Lambayeque
        {0x11, "Loreto"},                                    // Loreto
        {0x12, "Madre de Dios"},                             // MadreDeDios
        {0x13, "Moquegua"},                                  // Moquegua
        {0x14, "Pasco"},                                     // Pasco
        {0x15, "Piura"},                                     // Piura
        {0x16, "Puno"},                                      // Puno
        {0x17, "San Martín"},                                // SanMartin
        {0x18, "Tacna"},                                     // Tacna
        {0x19, "Tumbes"},                                    // Tumbes
        {0x1A, "Ucayali"},                                   // Ucayali
        {0x01, "St. Kitts and Nevis"},                       // Default
        {0x02, "Saint George Basseterre"},                   // SaintGeorgeBasseterre
        {0x03, "Christ Church Nichola Town"},                // ChristChurchNicholaTown
        {0x04, "Saint Anne Sandy Point"},                    // SaintAnneSandyPoint
        {0x05, "Saint George Gingerland"},                   // SaintGeorgeGingerland
        {0x06, "Saint James Windward"},                      // SaintJamesWindward
        {0x07, "Saint John Capesterre"},                     // SaintJohnCapesterre
        {0x08, "Saint John Figtree"},                        // SaintJohnFigtree
        {0x09, "Saint Mary Cayon"},                          // SaintMaryCayon
        {0x0A, "Saint Paul Capesterre"},                     // SaintPaulCapesterre
        {0x0B, "Saint Paul Charlestown"},                    // SaintPaulCharlestown
        {0x0C, "Saint Peter Basseterre"},                    // SaintPeterBasseterre
        {0x0D, "Saint Thomas Lowland"},                      // SaintThomasLowland
        {0x0E, "Saint Thomas Middle Island"},                // SaintThomasMiddleIsland
        {0x0F, "Trinity Palmetto Point"},                    // TrinityPalmettoPoint
        {0x01, "St. Lucia"},                                 // StLucia
        {0x01, "St. Vincent and the Grenadines"},            // Default
        {0x02, "Saint George Parish"},                       // SaintGeorgeParish
        {0x03, "Charlotte Parish"},                          // CharlotteParish
        {0x04, "Grenadines Parish"},                         // GrenadinesParish
        {0x05, "Saint Andrew Parish"},                       // SaintAndrewParish
        {0x06, "Saint David Parish"},                        // SaintDavidParish
        {0x07, "Saint Patrick Parish"},                      // SaintPatrickParish
        {0x01, "Suriname"},                                  // Default
        {0x02, "Paramaribo"},                                // Paramaribo
        {0x03, "Brokopondo"},                                // Brokopondo
        {0x04, "Commewijne"},                                // Commewijne
        {0x05, "Coronie"},                                   // Coronie
        {0x06, "Marowijne"},                                 // Marowijne
        {0x07, "Nickerie"},                                  // Nickerie
        {0x08, "Para"},                                      // Para
        {0x09, "Saramacca"},                                 // Saramacca
        {0x0A, "Sipaliwini"},                                // Sipaliwini
        {0x0B, "Wanica"},                                    // Wanica
        {0x01, "Trinidad and Tobago"},                       // Default
        {0x02, "Port-of-Spain"},                             // PortOfSpain
        {0x03, "Arima"},                                     // Arima
        {0x04, "Caroni"},                                    // Caroni
        {0x05, "Mayaro"},                                    // Mayaro
        {0x06, "Nariva"},                                    // Nariva
        {0x07, "Saint Andrew"},                              // SaintAndrew
        {0x08, "Saint David"},                               // SaintDavid
        {0x09, "Saint George"},                              // SaintGeorge
        {0x0A, "Saint Patrick"},                             // SaintPatrick
        {0x0B, "San Fernando"},                              // SanFernando
        {0x0C, "Tobago"},                                    // Tobago
        {0x0D, "Victoria"},                                  // Victoria
        {0x01, "Turks and Caicos Islands"},                  // Default
        {0x02, "Turks Islands"},                             // TurksIslands
        {0x03, "Caicos Islands"},                            // CaicosIslands
        {0x01, "United States"},                             // Default
        {0x02, "District of Columbia"},                      // DistrictOfColumbia
        {0x03, "Alaska"},                                    // Alaska
        {0x04, "Alabama"},                                   // Alabama
        {0x05, "Arkansas"},                                  // Arkansas
        {0x06, "Arizona"},                                   // Arizona
        {0x07, "California"},                                // California
        {0x08, "Colorado"},                                  // Colorado
        {0x09, "Connecticut"},                               // Connecticut
        {0x0A, "Delaware"},                                  // Delaware
        {0x0B, "Florida"},                                   // Florida
        {0x0C, "Georgia"},                                   // Georgia
        {0x0D, "Hawaii"},                                    // Hawaii
        {0x0E, "Iowa"},                                      // Iowa
        {0x0F, "Idaho"},                                     // Idaho
        {0x10, "Illinois"},                                  // Illinois
        {0x11, "Indiana"},                                   // Indiana
        {0x12, "Kansas"},                                    // Kansas
        {0x13, "Kentucky"},                                  // Kentucky
        {0x14, "Louisiana"},                                 // Louisiana
        {0x15, "Massachusetts"},                             // Massachusetts
        {0x16, "Maryland"},                                  // Maryland
        {0x17, "Maine"},                                     // Maine
        {0x18, "Michigan"},                                  // Michigan
        {0x19, "Minnesota"},                                 // Minnesota
        {0x1A, "Missouri"},                                  // Missouri
        {0x1B, "Mississippi"},                               // Mississippi
        {0x1C, "Montana"},                                   // Montana
        {0x1D, "North Carolina"},                            // NorthCarolina
        {0x1E, "North Dakota"},                              // NorthDakota
        {0x1F, "Nebraska"},                                  // Nebraska
        {0x20, "New Hampshire"},                             // NewHampshire
        {0x21, "New Jersey"},                                // NewJersey
        {0x22, "New Mexico"},                                // NewMexico
        {0x23, "Nevada"},                                    // Nevada
        {0x24, "New York"},                                  // NewYork
        {0x25, "Ohio"},                                      // Ohio
        {0x26, "Oklahoma"},                                  // Oklahoma
        {0x27, "Oregon"},                                    // Oregon
        {0x28, "Pennsylvania"},                              // Pennsylvania
        {0x29, "Rhode Island"},                              // RhodeIsland
        {0x2A, "South Carolina"},                            // SouthCarolina
        {0x2B, "South Dakota"},                              // SouthDakota
        {0x2C, "Tennessee"},                                 // Tennessee
        {0x2D, "Texas"},                                     // Texas
        {0x2E, "Utah"},                                      // Utah
        {0x2F, "Virginia"},                                  // Virginia
        {0x30, "Vermont"},                                   // Vermont
        {0x31, "Washington"},                                // Washington
        {0x32, "Wisconsin"},                                 // Wisconsin
        {0x33, "West Virginia"},                             // WestVirginia
        {0x34, "Wyoming"},                                   // Wyoming
        {0x35, "Puerto Rico"},                               // PuertoRico
        {0x36, "American Samoa"},                            // AmericanSamoa
        {0x37, "Guam"},                                      // Guam
        {0x38, "Northern Mariana Islands"},                  // NorthernMarianaIslands
        {0x39, "United States Minor Outlying Islands"},      // UnitedStatesMinorOutlyingIslands
        {0x3A, "US Virgin Islands"},                         // USVirginIslands
        {0x01, "Uruguay"},                                   // Default
        {0x02, "Montevideo"},                                // Montevideo
        {0x03, "Artigas"},                                   // Artigas
        {0x04, "Canelones"},                                 // Canelones
        {0x05, "Cerro Largo"},                               // CerroLargo
        {0x06, "Colonia"},                                   // Colonia
        {0x07, "Durazno"},                                   // Durazno
        {0x08, "Flores"},                                    // Flores
        {0x09, "Florida"},                                   // Florida
        {0x0A, "Lavalleja"},                                 // Lavalleja
        {0x0B, "Maldonado"},                                 // Maldonado
        {0x0C, "Paysandú"},                                  // Paysandu
        {0x0D, "Río Negro"},                                 // RioNegro
        {0x0E, "Rivera"},                                    // Rivera
        {0x0F, "Rocha"},                                     // Rocha
        {0x10, "Salto"},                                     // Salto
        {0x11, "San José"},                                  // SanJose
        {0x12, "Soriano"},                                   // Soriano
        {0x13, "Tacuarembó"},                                // Tacuarembo
        {0x14, "Treinta y Tres"},                            // TreintaYTres
        {0x01, "US Virgin Islands"},                         // USVirginIslands
        {0x01, "Venezuela"},                                 // Default
        {0x02, "Distrito Federal"},                          // DistritoFederal
        {0x03, "Amazonas"},                                  // Amazonas
        {0x04, "Anzoátegui"},                                // Anzoategui
        {0x05, "Apure"},                                     // Apure
        {0x06, "Aragua"},                                    // Aragua
        {0x07, "Barinas"},                                   // Barinas
        {0x08, "Bolívar"},                                   // Bolivar
        {0x09, "Carabobo"},                                  // Carabobo
        {0x0A, "Cojedes"},                                   // Cojedes
        {0x0B, "Delta Amacuro"},                             // DeltaAmacuro
        {0x0C, "Falcón"},                                    // Falcon
        {0x0D, "Guárico"},                                   // Guarico
        {0x0E, "Lara"},                                      // Lara
        {0x0F, "Mérida"},                                    // Merida
        {0x10, "Miranda"},                                   // Miranda
        {0x11, "Monagas"},                                   // Monagas
        {0x12, "Nueva Esparta"},                             // NuevaEsparta
        {0x13, "Portuguesa"},                                // Portuguesa
        {0x14, "Sucre"},                                     // Sucre
        {0x15, "Táchira"},                                   // Tachira
        {0x16, "Trujillo"},                                  // Trujillo
        {0x17, "Yaracuy"},                                   // Yaracuy
        {0x18, "Zulia"},                                     // Zulia
        {0x19, "Dependencias Federales"},                    // DependenciasFederales
        {0x1A, "Vargas"},                                    // Vargas
        {0x01, "Armenia"},                                   // Default
        {0x02, "Yerevan"},                                   // Yerevan
        {0x03, "Aragatsotn"},                                // Aragatsotn
        {0x04, "Ararat"},                                    // Ararat
        {0x05, "Armavir"},                                   // Armavir
        {0x06, "Gegharkunik"},                               // Gegharkunik
        {0x07, "Kotayk"},                                    // Kotayk
        {0x08, "Lori"},                                      // Lori
        {0x09, "Shirak"},                                    // Shirak
        {0x0A, "Syunik"},                                    // Syunik
        {0x0B, "Tavush"},                                    // Tavush
        {0x0C, "Vayots Dzor"},                               // VayotsDzor
        {0x01, "Belarus"},                                   // Default
        {0x02, "Minsk"},                                     // Minsk
        {0x03, "Brest"},                                     // Brest
        {0x04, "Gomel"},                                     // Gomel
        {0x05, "Grodno"},                                    // Grodno
        {0x06, "Mogilev"},                                   // Mogilev
        {0x07, "Vitebsk"},                                   // Vitebsk
        {0x01, "Georgia"},                                   // Default
        {0x02, "Tbilisi"},                                   // Tbilisi
        {0x03, "Abkhazia"},                                  // Abkhazia
        {0x04, "Adjara"},                                    // Adjara
        {0x05, "Guria"},                                     // Guria
        {0x06, "Imereti"},                                   // Imereti
        {0x07, "Kakheti"},                                   // Kakheti
        {0x08, "Kvemo Kartli"},                              // KvemoKartli
        {0x09, "Mtskheta-Mtianeti"},                         // MtskhetaMtianeti
        {0x0A, "Racha-Lechkhumi and Kvemo Svaneti"},         // RachaLechkhumiAndKvemoSvaneti
        {0x0B, "Samegrelo-Zemo Svaneti"},                    // SamegreloZemoSvaneti
        {0x0C, "Samtskhe-Javakheti"},                        // SamtskheJavakheti
        {0x0D, "Shida Kartli"},                              // ShidaKartli
        {0x01, "Kosovo"},                                    // Default
        {0x02, "District of Pristina"},                      // DistrictOfPristina
        {0x03, "District of Ferizaj"},                       // DistrictOfFerizaj
        {0x04, "District of Gjakova"},                       // DistrictOfGjakova
        {0x05, "District of Gjilan"},                        // DistrictOfGjilan
        {0x06, "District of Mitrovica"},                     // DistrictOfMitrovica
        {0x07, "District of Peć"},                           // DistrictOfPec
        {0x08, "District of Prizren"},                       // DistrictOfPrizren
        {0x01, "Abkhazia"},                                  // Default
        {0x02, "Sukhumi District"},                          // SukhumiDistrict
        {0x03, "Gagra District"},                            // GagraDistrict
        {0x04, "Gali District"},                             // GaliDistrict
        {0x05, "Gudauta District"},                          // GudautaDistrict
        {0x06, "Gulripshi District"},                        // GulripshiDistrict
        {0x07, "Ochamchira District"},                       // OchamchiraDistrict
        {0x08, "Tkvarcheli District"},                       // TkvarcheliDistrict
        {0x01, "Artsakh"},                                   // Default
        {0x02, "Stepanakert"},                               // Stepanakert
        {0x03, "Askeran Province"},                          // AskeranProvince
        {0x04, "Hadrut Province"},                           // HadrutProvince
        {0x05, "Kashatagh Province"},                        // KashataghProvince
        {0x06, "Martakert Province"},                        // MartakertProvince
        {0x07, "Martuni Province"},                          // MartuniProvince
        {0x08, "Shahumyan Province"},                        // ShahumyanProvince
        {0x09, "Shushi Province"},                           // ShushiProvince
        {0x01, "Catalonia"},                                 // Default
        {0x02, "Barcelona"},                                 // Barcelona
        {0x03, "Alt Pirineu"},                               // AltPirineu
        {0x04, "Camp de Tarragona"},                         // CampDeTarragona
        {0x05, "Central Catalonia"},                         // CentralCatalonia
        {0x06, "Girona"},                                    // Girona
        {0x07, "Ponent"},                                    // Ponent
        {0x08, "Penedès"},                                   // Penedes
        {0x09, "Terres de l'Ebre"},                          // TerresDeLEbre
        {0x0A, "Aran Valley"},                               // AranValley
        {0x0B, "Northern Catalonia"},                        // NorthernCatalonia
        {0x01, "Northern Cyprus"},                           // Default
        {0x02, "Lefkoşa District"},                          // LefkosaDistrict
        {0x03, "Gazimağusa District"},                       // GazimagusaDistrict
        {0x04, "Girne District"},                            // GirneDistrict
        {0x05, "Güzelyurt District"},                        // GuzelyurtDistrict
        {0x06, "İskele District"},                           // IskeleDistrict
        {0x07, "Lefke District"},                            // LefkeDistrict
        {0x01, "England"},                                   // Default
        {0x02, "London"},                                    // London
        {0x03, "Bedfordshire"},                              // Bedfordshire
        {0x04, "Berkshire"},                                 // Berkshire
        {0x05, "Bristol"},                                   // Bristol
        {0x06, "Buckinghamshire"},                           // Buckinghamshire
        {0x07, "Cambridgeshire"},                            // Cambridgeshire
        {0x08, "Cheshire"},                                  // Cheshire
        {0x09, "Cornwall"},                                  // Cornwall
        {0x0A, "Cumbria"},                                   // Cumbria
        {0x0B, "Derbyshire"},                                // Derbyshire
        {0x0C, "Devon"},                                     // Devon
        {0x0D, "Dorset"},                                    // Dorset
        {0x0E, "Durham"},                                    // Durham
        {0x0F, "Essex"},                                     // Essex
        {0x10, "Gloucestershire"},                           // Gloucestershire
        {0x11, "Hampshire"},                                 // Hampshire
        {0x12, "Herefordshire"},                             // Herefordshire
        {0x13, "Hertfordshire"},                             // Hertfordshire
        {0x14, "Isle of Wight"},                             // IsleOfWight
        {0x15, "Kent"},                                      // Kent
        {0x16, "Lancashire"},                                // Lancashire
        {0x17, "Leicestershire"},                            // Leicestershire
        {0x18, "Lincolnshire"},                              // Lincolnshire
        {0x19, "Manchester"},                                // Manchester
        {0x1A, "Merseyside"},                                // Merseyside
        {0x1B, "Norfolk"},                                   // Norfolk
        {0x1C, "Northamptonshire"},                          // Northamptonshire
        {0x1D, "Northumberland"},                            // Northumberland
        {0x1E, "Nottinghamshire"},                           // Nottinghamshire
        {0x1F, "Oxfordshire"},                               // Oxfordshire
        {0x20, "Rutland"},                                   // Rutland
        {0x21, "Shropshire"},                                // Shropshire
        {0x22, "Somerset"},                                  // Somerset
        {0x23, "Staffordshire"},                             // Staffordshire
        {0x24, "Suffolk"},                                   // Suffolk
        {0x25, "Surrey"},                                    // Surrey
        {0x26, "East Sussex"},                               // EastSussex
        {0x27, "West Sussex"},                               // WestSussex
        {0x28, "Tyne and Wear"},                             // TyneAndWear
        {0x29, "Warwickshire"},                              // Warwickshire
        {0x2A, "West Midlands"},                             // WestMidlands
        {0x2B, "Wiltshire"},                                 // Wiltshire
        {0x2C, "Worcestershire"},                            // Worcestershire
        {0x2D, "East Yorkshire"},                            // EastYorkshire
        {0x2E, "North Yorkshire"},                           // NorthYorkshire
        {0x2F, "South Yorkshire"},                           // SouthYorkshire
        {0x30, "West Yorkshire"},                            // WestYorkshire
        {0x01, "South Ossetia"},                             // Default
        {0x02, "Tskhinvali District"},                       // TskhinvaliDistrict
        {0x03, "Dzau District"},                             // DzauDistrict
        {0x04, "Leningor District"},                         // LeningorDistrict
        {0x05, "Znaur District"},                            // ZnaurDistrict
        {0x01, "Transnistria"},                              // Default
        {0x02, "Tiraspol"},                                  // Tiraspol
        {0x03, "Bender"},                                    // Bender
        {0x04, "Camenca District"},                          // CamencaDistrict
        {0x05, "Dubasari District"},                         // DubasariDistrict
        {0x06, "Grigoriopol District"},                      // GrigoriopolDistrict
        {0x07, "Rîbniza District"},                          // RibnizaDistrict
        {0x08, "Slobozia District"},                         // SloboziaDistrict
        {0x01, "Bougainville"},                              // Default
        {0x02, "North Region"},                              // NorthRegion
        {0x03, "Central Region"},                            // CentralRegion
        {0x04, "South Region"},                              // SouthRegion
        {0x01, "Åland"},                                     // Aland
        {0x01, "Faroe Islands"},                             // Default
        {0x02, "Streymoy"},                                  // Streymoy
        {0x03, "Eysturoy"},                                  // Eysturoy
        {0x04, "Nordoyar"},                                  // Nordoyar
        {0x04, "Norðoyar"},                                  // NordoyarER13
        {0x05, "Sandoy"},                                    // Sandoy
        {0x06, "Suduroy"},                                   // Suduroy
        {0x06, "Suðuroy"},                                   // SuduroyER13
        {0x07, "Vágar"},                                     // Vagar
        {0x01, "Albania"},                                   // Default
        {0x02, "Tirana"},                                    // Tirana
        {0x03, "Berat"},                                     // Berat
        {0x04, "Dibër"},                                     // Diber
        {0x05, "Durrës"},                                    // Durres
        {0x06, "Elbasan"},                                   // Elbasan
        {0x07, "Fier"},                                      // Fier
        {0x08, "Gjirokastër"},                               // Gjirokaster
        {0x09, "Korcë"},                                     // Korce
        {0x0A, "Kukës"},                                     // Kukes
        {0x0B, "Lezhë"},                                     // Lezhe
        {0x0C, "Shkodër"},                                   // Shkoder
        {0x0D, "Vlorë"},                                     // Vlore
        {0x01, "Australia"},                                 // Default
        {0x02, "Australian Capital Territory"},              // AustralianCapitalTerritory
        {0x03, "New South Wales"},                           // NewSouthWales
        {0x04, "Northern Territory"},                        // NorthernTerritory
        {0x05, "Queensland"},                                // Queensland
        {0x06, "South Australia"},                           // SouthAustralia
        {0x07, "Tasmania"},                                  // Tasmania
        {0x08, "Victoria"},                                  // Victoria
        {0x09, "Western Australia"},                         // WesternAustralia
        {0x0A, "Australian Antarctic Territory"},            // AustralianAntarcticTerritory
        {0x0B, "Christmas Island"},                          // ChristmasIsland
        {0x0C, "Cocos (Keeling) Islands"},                   // CocosKeelingIslands
        {0x0D, "Coral Sea Islands"},                         // CoralSeaIslands
        {0x0E, "Heard Island and McDonald Islands"},         // HeardIslandAndMcDonaldIslands
        {0x0F, "Norfolk Island"},                            // NorfolkIsland
        {0x01, "Austria"},                                   // Default
        {0x02, "Vienna"},                                    // Vienna
        {0x03, "Burgenland"},                                // Burgenland
        {0x04, "Carinthia"},                                 // Carinthia
        {0x05, "Lower Austria"},                             // LowerAustria
        {0x06, "Upper Austria"},                             // UpperAustria
        {0x07, "Salzburg"},                                  // Salzburg
        {0x08, "Styria"},                                    // Styria
        {0x09, "Tyrol"},                                     // Tyrol
        {0x0A, "Vorarlberg"},                                // Vorarlberg
        {0x01, "Belgium"},                                   // Default
        {0x02, "Brussels Region"},                           // BrusselsRegion
        {0x03, "Flanders"},                                  // Flanders
        {0x04, "Wallonia"},                                  // Wallonia
        {0x01, "Bosnia & Herzegovina"},                      // Default
        {0x02, "Fed. of Bosnia and Herzegovina"},            // FedOfBosniaAndHerzegovina
        {0x03, "Republika Srpska"},                          // RepublikaSrpska
        {0x04, "Brcko Distrikt"},                            // BrckoDistrikt
        {0x01, "Botswana"},                                  // Default
        {0x02, "South-East"},                                // SouthEast
        {0x03, "Central"},                                   // Central
        {0x04, "Ghanzi"},                                    // Ghanzi
        {0x05, "Kgalagadi"},                                 // Kgalagadi
        {0x06, "Kgatleng"},                                  // Kgatleng
        {0x07, "Kweneng"},                                   // Kweneng
        {0x08, "North-East"},                                // NorthEast
        {0x09, "North-West"},                                // NorthWest
        {0x0A, "Southern"},                                  // Southern
        {0x01, "Bulgaria"},                                  // Default
        {0x02, "Sofia City"},                                // SofiaCity
        {0x03, "Sofia Province"},                            // SofiaProvince
        {0x04, "Blagoevgrad"},                               // Blagoevgrad
        {0x05, "Pleven"},                                    // Pleven
        {0x06, "Vidin"},                                     // Vidin
        {0x07, "Varna"},                                     // Varna
        {0x08, "Burgas"},                                    // Burgas
        {0x09, "Dobric"},                                    // Dobric
        {0x0A, "Gabrovo"},                                   // Gabrovo
        {0x0B, "Haskovo"},                                   // Haskovo
        {0x0C, "Yambol"},                                    // Yambol
        {0x0D, "Kardzhali"},                                 // Kardzhali
        {0x0E, "Kyustendil"},                                // Kyustendil
        {0x0F, "Lovech"},                                    // Lovech
        {0x10, "Montana"},                                   // Montana
        {0x11, "Pazardzhik"},                                // Pazardzhik
        {0x12, "Pernik"},                                    // Pernik
        {0x13, "Plovdiv"},                                   // Plovdiv
        {0x14, "Razgrad"},                                   // Razgrad
        {0x15, "Ruse"},                                      // Ruse
        {0x16, "Silistra"},                                  // Silistra
        {0x17, "Sliven"},                                    // Sliven
        {0x18, "Smolyan"},                                   // Smolyan
        {0x19, "Stara Zagora"},                              // StaraZagora
        {0x1A, "Shumen"},                                    // Shumen
        {0x1B, "Targovishte"},                               // Targovishte
        {0x1C, "Veliko Tarnovo"},                            // VelikoTarnovo
        {0x1D, "Vratsa"},                                    // Vratsa
        {0x01, "Croatia"},                                   // Default
        {0x02, "Zagreb Region"},                             // ZagrebRegion
        {0x02, "Zagreb"},                                    // Zagreb
        {0x03, "Central Croatia"},                           // CentralCroatia
        {0x03, "Varazdin"},                                  // Varazdin
        {0x04, "Adriatic Croatia"},                          // AdriaticCroatia
        {0x04, "Istria"},                                    // Istria
        {0x05, "East Croatia"},                              // EastCroatia
        {0x05, "Osijek-Baranja"},                            // OsijekBaranja
        {0x06, "Bjelovar-Bilogora"},                         // BjelovarBilogora
        {0x07, "Brod-Posavina"},                             // BrodPosavina
        {0x08, "Dubrovnik-Neretva"},                         // DubrovnikNeretva
        {0x09, "Karlovac"},                                  // Karlovac
        {0x0A, "Koprivnica-Krizevci"},                       // KoprivnicaKrizevci
        {0x0B, "Krapina-Zagorje"},                           // KrapinaZagorje
        {0x0C, "Lika-Senj"},                                 // LikaSenj
        {0x0D, "Medjimurje"},                                // Medjimurje
        {0x0E, "Pozega-Slavonia"},                           // PozegaSlavonia
        {0x0F, "Primorje-Gorski Kotar"},                     // PrimorjeGorskiKotar
        {0x10, "Sisak-Moslavina"},                           // SisakMoslavina
        {0x11, "Split-Dalmatia"},                            // SplitDalmatia
        {0x12, "Sibenik-Knin"},                              // SibenikKnin
        {0x13, "Virovitica-Podravina"},                      // ViroviticaPodravina
        {0x14, "Vukovar-Srijem"},                            // VukovarSrijem
        {0x15, "Zadar"},                                     // Zadar
        {0x01, "Cyprus"},                                    // Default
        {0x02, "Nicosia"},                                   // Nicosia
        {0x03, "Famagusta"},                                 // Famagusta
        {0x04, "Kyrenia"},                                   // Kyrenia
        {0x05, "Larnaca"},                                   // Larnaca
        {0x06, "Limassol"},                                  // Limassol
        {0x07, "Paphos"},                                    // Paphos
        {0x01, "Czechia"},                                   // Default
        {0x02, "Prague"},                                    // Prague
        {0x03, "Central Bohemian Region"},                   // CentralBohemianRegion
        {0x04, "South Bohemian Region"},                     // SouthBohemianRegion
        {0x05, "Plzen Region"},                              // PlzenRegion
        {0x06, "Karlovy Vary Region"},                       // KarlovyVaryRegion
        {0x07, "Ústi nad Labem Region"},                     // UstiNadLabemRegion
        {0x08, "Liberec Region"},                            // LiberecRegion
        {0x09, "Hradec Králové Region"},                     // HradecKraloveRegion
        {0x0A, "Pardubice Region"},                          // PardubiceRegion
        {0x0B, "Olomouc Region"},                            // OlomoucRegion
        {0x0C, "Moravian-Silesian Region"},                  // MoravianSilesianRegion
        {0x0D, "South Moravian Region"},                     // SouthMoravianRegion
        {0x0E, "Zlín Region"},                               // ZlinRegion
        {0x0F, "Vysocina Region"},                           // VysocinaRegion
        {0x01, "Denmark"},                                   // Default
        {0x02, "Copenhagen"},                                // Copenhagen
        {0x03, "Frederiksberg"},                             // Frederiksberg
        {0x04, "Copenhagen County"},                         // CopenhagenCounty
        {0x05, "Frederiksborg"},                             // Frederiksborg
        {0x06, "Roskilde"},                                  // Roskilde
        {0x07, "West Zealand"},                              // WestZealand
        {0x08, "Storstrøm"},                                 // Storstrom
        {0x09, "Funen"},                                     // Funen
        {0x0A, "South Jutland"},                             // SouthJutland
        {0x0B, "Ribe"},                                      // Ribe
        {0x0C, "Vejle"},                                     // Vejle
        {0x0D, "Ringkjøbing"},                               // Ringkjobing
        {0x0E, "Viborg"},                                    // Viborg
        {0x0F, "North Jutland"},                             // NorthJutland
        {0x10, "Århus"},                                     // Arhus
        {0x11, "Bornholm"},                                  // Bornholm
        {0x12, "Greenland"},                                 // Greenland
        {0x01, "Estonia"},                                   // Default
        {0x02, "Harju"},                                     // Harju
        {0x03, "Hiiu"},                                      // Hiiu
        {0x04, "Ida-Viru"},                                  // IdaViru
        {0x05, "Jõgeva"},                                    // Jogeva
        {0x06, "Järva"},                                     // Jarva
        {0x07, "Lääne"},                                     // Laane
        {0x08, "Lääne-Viru"},                                // LaaneViru
        {0x09, "Põlva"},                                     // Polva
        {0x0A, "Pärnu"},                                     // Parnu
        {0x0B, "Rapla"},                                     // Rapla
        {0x0C, "Saare"},                                     // Saare
        {0x0D, "Tartu"},                                     // Tartu
        {0x0E, "Valga"},                                     // Valga
        {0x0F, "Viljandi"},                                  // Viljandi
        {0x10, "Võru"},                                      // Voru
        {0x01, "Finland"},                                   // Default
        {0x02, "Southern Finland"},                          // SouthernFinland
        {0x02, "Uusimaa"},                                   // Uusimaa
        {0x03, "Western Finland"},                           // WesternFinland
        {0x03, "Varsinais-Suomi"},                           // VarsinaisSuomi
        {0x04, "Eastern Finland"},                           // EasternFinland
        {0x04, "South Savo"},                                // SouthSavo
        {0x05, "Province of Oulu"},                          // ProvinceOfOulu
        {0x05, "North Ostrobothnia"},                        // NorthOstrobothnia
        {0x06, "Lapland"},                                   // Lapland
        {0x07, "Åland"},                                     // Aland
        {0x08, "South Karelia"},                             // SouthKarelia
        {0x09, "South Ostrobothnia"},                        // SouthOstrobothnia
        {0x0A, "Kainuu"},                                    // Kainuu
        {0x0B, "Kanta-Häme"},                                // KantaHame
        {0x0C, "Central Ostrobothnia"},                      // CentralOstrobothnia
        {0x0D, "Keski-Suomi"},                               // KeskiSuomi
        {0x0E, "Kymenlaakso"},                               // Kymenlaakso
        {0x0F, "Pirkanmaa"},                                 // Pirkanmaa
        {0x10, "Ostrobothnia"},                              // Ostrobothnia
        {0x11, "North Karelia"},                             // NorthKarelia
        {0x12, "North Savo"},                                // NorthSavo
        {0x13, "Päijät-Häme"},                               // PaijatHame
        {0x14, "Satakunta"},                                 // Satakunta
        {0x01, "France"},                                    // Default
        {0x02, "Île-de-France"},                             // IleDeFrance
        {0x03, "Alsace"},                                    // Alsace
        {0x04, "Aquitaine"},                                 // Aquitaine
        {0x05, "Auvergne"},                                  // Auvergne
        {0x06, "Lower Normandy"},                            // LowerNormandy
        {0x07, "Burgundy"},                                  // Burgundy
        {0x08, "Brittany"},                                  // Brittany
        {0x09, "Centre-Loire Valley"},                       // CentreLoireValley
        {0x0A, "Champagne-Ardenne"},                         // ChampagneArdenne
        {0x0B, "Corsica"},                                   // Corsica
        {0x0C, "Franche-Comté"},                             // FrancheComte
        {0x0D, "Upper Normandy"},                            // UpperNormandy
        {0x0E, "Languedoc-Roussillon"},                      // LanguedocRoussillon
        {0x0F, "Limousin"},                                  // Limousin
        {0x10, "Lorraine"},                                  // Lorraine
        {0x11, "Midi-Pyrénées"},                             // MidiPyrenees
        {0x12, "Nord-Pas-de-Calais"},                        // NordPasDeCalais
        {0x13, "Western Loire Valley"},                      // WesternLoireValley
        {0x13, "Pays de la Loire"},                          // PaysDeLaLoire
        {0x14, "Picardy"},                                   // Picardy
        {0x15, "Poitou-Charentes"},                          // PoitouCharentes
        {0x16, "Provence-Alpes-Côte d'Azur"},                // ProvenceAlpesCoteDAzur
        {0x17, "Rhône-Alpes"},                               // RhoneAlpes
        {0x18, "Guadeloupe"},                                // Guadeloupe
        {0x19, "Martinique"},                                // Martinique
        {0x1A, "French Guiana"},                             // FrenchGuiana
        {0x1B, "Réunion"},                                   // Reunion
        {0x1C, "Mayotte"},                                   // Mayotte
        {0x1D, "Auvergne-Rhône-Alpes"},                      // AuvergneRhoneAlpes
        {0x1E, "Bourgogne-Franche-Comté"},                   // BourgogneFrancheComte
        {0x1F, "Grand Est"},                                 // GrandEst
        {0x20, "Hauts-de-France"},                           // HautsDeFrance
        {0x21, "Normandy"},                                  // Normandy
        {0x22, "New Aquitaine"},                             // NewAquitaine
        {0x23, "Occitania-Northern Catalonia"},              // OccitaniaNorthernCatalonia
        {0x01, "Germany"},                                   // Default
        {0x02, "Berlin"},                                    // Berlin
        {0x03, "Hesse"},                                     // Hesse
        {0x04, "Baden-Württemberg"},                         // BadenWurttemberg
        {0x05, "Bavaria"},                                   // Bavaria
        {0x06, "Brandenburg"},                               // Brandenburg
        {0x07, "Bremen"},                                    // Bremen
        {0x08, "Hamburg"},                                   // Hamburg
        {0x09, "Mecklenburg-Western Pomerania"},             // MecklenburgWesternPomerania
        {0x0A, "Lower Saxony"},                              // LowerSaxony
        {0x0B, "North Rhine-Westphalia"},                    // NorthRhineWestphalia
        {0x0C, "Rhineland-Palatinate"},                      // RhinelandPalatinate
        {0x0D, "Saarland"},                                  // Saarland
        {0x0E, "Saxony"},                                    // Saxony
        {0x0F, "Saxony-Anhalt"},                             // SaxonyAnhalt
        {0x10, "Schleswig-Holstein"},                        // SchleswigHolstein
        {0x11, "Thuringia"},                                 // Thuringia
        {0x01, "Greece"},                                    // Default
        {0x02, "Attica"},                                    // Attica
        {0x03, "Central Greece"},                            // CentralGreece
        {0x04, "Central Macedonia"},                         // CentralMacedonia
        {0x05, "Crete"},                                     // Crete
        {0x06, "East Macedonia and Thrace"},                 // EastMacedoniaAndThrace
        {0x07, "Epirus"},                                    // Epirus
        {0x08, "Ionian Islands"},                            // IonianIslands
        {0x09, "North Aegean"},                              // NorthAegean
        {0x0A, "Peloponnese"},                               // Peloponnese
        {0x0B, "South Aegean"},                              // SouthAegean
        {0x0C, "Thessaly"},                                  // Thessaly
        {0x0D, "West Greece"},                               // WestGreece
        {0x0E, "West Macedonia"},                            // WestMacedonia
        {0x01, "Hungary"},                                   // Default
        {0x02, "Budapest"},                                  // Budapest
        {0x03, "Bács-Kiskun"},                               // BacsKiskun
        {0x04, "Baranya"},                                   // Baranya
        {0x05, "Békés"},                                     // Bekes
        {0x06, "Borsod-Abaúj-Zemplén"},                      // BorsodAbaujZemplen
        {0x07, "Csongrád"},                                  // Csongrad
        {0x08, "Fejér"},                                     // Fejer
        {0x09, "Gyor-Moson-Sopron"},                         // GyorMosonSopron
        {0x0A, "Hajdú-Bihar"},                               // HajduBihar
        {0x0B, "Heves"},                                     // Heves
        {0x0C, "Jász-Nagykun-Szolnok"},                      // JaszNagykunSzolnok
        {0x0D, "Komárom-Esztergom"},                         // KomaromEsztergom
        {0x0E, "Nógrád"},                                    // Nograd
        {0x0F, "Pest"},                                      // Pest
        {0x10, "Somogy"},                                    // Somogy
        {0x11, "Szabolcs-Szatmár-Bereg"},                    // SzabolcsSzatmarBereg
        {0x12, "Tolna"},                                     // Tolna
        {0x13, "Vas"},                                       // Vas
        {0x14, "Veszprém"},                                  // Veszprem
        {0x15, "Zala"},                                      // Zala
        {0x01, "Iceland"},                                   // Default
        {0x02, "Capital Region"},                            // CapitalRegion
        {0x03, "Eastland"},                                  // Eastland
        {0x04, "Northland East"},                            // NorthlandEast
        {0x05, "Northland West"},                            // NorthlandWest
        {0x06, "Southland"},                                 // Southland
        {0x07, "Southern Peninsula"},                        // SouthernPeninsula
        {0x08, "Western Fjords"},                            // WesternFjords
        {0x09, "Westland"},                                  // Westland
        {0x01, "Ireland"},                                   // Default
        {0x02, "Dublin"},                                    // Dublin
        {0x03, "Border"},                                    // Border
        {0x03, "Louth"},                                     // Louth
        {0x04, "West"},                                      // West
        {0x04, "Galway"},                                    // Galway
        {0x05, "Midland"},                                   // Midland
        {0x05, "Westmeath"},                                 // Westmeath
        {0x06, "Mid-East"},                                  // MidEast
        {0x06, "Kildare"},                                   // Kildare
        {0x07, "Mid-West"},                                  // MidWest
        {0x07, "Limerick"},                                  // Limerick
        {0x08, "South-East"},                                // SouthEast
        {0x08, "Waterford"},                                 // Waterford
        {0x09, "South-West"},                                // SouthWest
        {0x09, "Cork"},                                      // Cork
        {0x0A, "Carlow"},                                    // Carlow
        {0x0B, "Cavan"},                                     // Cavan
        {0x0C, "Clare"},                                     // Clare
        {0x0D, "Donegal"},                                   // Donegal
        {0x0E, "Kerry"},                                     // Kerry
        {0x0F, "Kilkenny"},                                  // Kilkenny
        {0x10, "Laois"},                                     // Laois
        {0x11, "Leitrim"},                                   // Leitrim
        {0x12, "Longford"},                                  // Longford
        {0x13, "Mayo"},                                      // Mayo
        {0x14, "Meath"},                                     // Meath
        {0x15, "Monaghan"},                                  // Monaghan
        {0x16, "Offaly"},                                    // Offaly
        {0x17, "Roscommon"},                                 // Roscommon
        {0x18, "Sligo"},                                     // Sligo
        {0x19, "Tipperary"},                                 // Tipperary
        {0x1A, "Wexford"},                                   // Wexford
        {0x1B, "Wicklow"},                                   // Wicklow
        {0x1C, "Antrim"},                                    // Antrim
        {0x1D, "Armagh"},                                    // Armagh
        {0x1E, "Derry"},                                     // Derry
        {0x1F, "Down"},                                      // Down
        {0x20, "Fermanagh"},                                 // Fermanagh
        {0x21, "Tyrone"},                                    // Tyrone
        {0x01, "Italy"},                                     // Default
        {0x02, "Lazio"},                                     // Lazio
        {0x03, "Aosta Valley"},                              // AostaValley
        {0x04, "Piedmont"},                                  // Piedmont
        {0x05, "Liguria"},                                   // Liguria
        {0x06, "Lombardy"},                                  // Lombardy
        {0x07, "Trentino-South Tyrol"},                      // TrentinoSouthTyrol
        {0x08, "Veneto"},                                    // Veneto
        {0x09, "Friuli Venezia Giulia"},                     // FriuliVeneziaGiulia
        {0x0A, "Emilia-Romagna"},                            // EmiliaRomagna
        {0x0B, "Tuscany"},                                   // Tuscany
        {0x0C, "Umbria"},                                    // Umbria
        {0x0D, "Marche"},                                    // Marche
        {0x0E, "Abruzzo"},                                   // Abruzzo
        {0x0F, "Molise"},                                    // Molise
        {0x10, "Campania"},                                  // Campania
        {0x11, "Apulia"},                                    // Apulia
        {0x12, "Basilicata"},                                // Basilicata
        {0x13, "Calabria"},                                  // Calabria
        {0x14, "Sicily"},                                    // Sicily
        {0x15, "Sardinia"},                                  // Sardinia
        {0x01, "Latvia"},                                    // Default
        {0x02, "Riga"},                                      // Riga
        {0x03, "Kuldiga"},                                   // Kuldiga
        {0x04, "Liepaja"},                                   // Liepaja
        {0x05, "Talsi"},                                     // Talsi
        {0x06, "Ventspils"},                                 // Ventspils
        {0x07, "Saldus"},                                    // Saldus
        {0x08, "Tukums"},                                    // Tukums
        {0x09, "Aizkraukle"},                                // Aizkraukle
        {0x0A, "Aluksne"},                                   // Aluksne
        {0x0B, "Cesis"},                                     // Cesis
        {0x0C, "Gulbene"},                                   // Gulbene
        {0x0D, "Madona"},                                    // Madona
        {0x0E, "Limbazi"},                                   // Limbazi
        {0x0F, "Ogre"},                                      // Ogre
        {0x10, "Valka"},                                     // Valka
        {0x11, "Valmiera"},                                  // Valmiera
        {0x12, "Balvi"},                                     // Balvi
        {0x13, "Daugavpils"},                                // Daugavpils
        {0x14, "Jekabpils"},                                 // Jekabpils
        {0x15, "Kraslava"},                                  // Kraslava
        {0x16, "Ludza"},                                     // Ludza
        {0x17, "Preili"},                                    // Preili
        {0x18, "Rezekne"},                                   // Rezekne
        {0x19, "Bauska"},                                    // Bauska
        {0x1A, "Dobele"},                                    // Dobele
        {0x1B, "Jelgava"},                                   // Jelgava
        {0x01, "Lesotho"},                                   // Default
        {0x02, "Maseru"},                                    // Maseru
        {0x03, "Berea"},                                     // Berea
        {0x04, "Butha-Buthe"},                               // ButhaButhe
        {0x05, "Leribe"},                                    // Leribe
        {0x06, "Mafeteng"},                                  // Mafeteng
        {0x07, "Mohale's Hoek"},                             // MohaleSHoek
        {0x08, "Mokhotlong"},                                // Mokhotlong
        {0x09, "Qacha's Nek"},                               // QachaSNek
        {0x0A, "Quthing"},                                   // Quthing
        {0x0B, "Thaba-Tseka"},                               // ThabaTseka
        {0x01, "Liechtenstein"},                             // Default
        {0x02, "Upper Country"},                             // UpperCountry
        {0x02, "Oberland"},                                  // Oberland
        {0x03, "Lower Country"},                             // LowerCountry
        {0x03, "Unterland"},                                 // Unterland
        {0x01, "Lithuania"},                                 // Default
        {0x02, "Vilnius"},                                   // Vilnius
        {0x03, "Alytus"},                                    // Alytus
        {0x04, "Kaunas"},                                    // Kaunas
        {0x05, "Klaipeda"},                                  // Klaipeda
        {0x06, "Marijampole"},                               // Marijampole
        {0x07, "Panevezys"},                                 // Panevezys
        {0x08, "Šiauliai"},                                  // SiauliaiVanilla
        {0x08, "Siauliai"},                                  // Siauliai
        {0x09, "Taurage"},                                   // Taurage
        {0x0A, "Telšiai"},                                   // TelsiaiVanilla
        {0x0A, "Telsiai"},                                   // Telsiai
        {0x0B, "Utena"},                                     // Utena
        {0x01, "Luxembourg"},                                // Default
        {0x02, "Luxembourg"},                                // Luxembourg
        {0x03, "Diekirch"},                                  // Diekirch
        {0x03, "Dikrech"},                                   // Dikrech
        {0x04, "Grevenmacher"},                              // Grevenmacher
        {0x04, "Gréiwemaacher"},                             // Greiwemaacher
        {0x05, "Esch-Uelzecht"},                             // EschUelzecht
        {0x06, "Iechternach"},                               // Iechternach
        {0x07, "Kapellen"},                                  // Kapellen
        {0x08, "Klierf"},                                    // Klierf
        {0x09, "Miersch"},                                   // Miersch
        {0x0A, "Réiden"},                                    // Reiden
        {0x0B, "Réimech"},                                   // Reimech
        {0x0C, "Veianen"},                                   // Veianen
        {0x0D, "Wolz"},                                      // Wolz
        {0x01, "North Macedonia"},                           // Default
        {0x02, "Skopje"},                                    // Skopje
        {0x03, "Eastern"},                                   // Eastern
        {0x04, "Northeastern"},                              // Northeastern
        {0x05, "Pelagonia"},                                 // Pelagonia
        {0x06, "Polog"},                                     // Polog
        {0x07, "Southeastern"},                              // Southeastern
        {0x08, "Southwestern"},                              // Southwestern
        {0x09, "Vardar"},                                    // Vardar
        {0x01, "Malta"},                                     // Default
        {0x02, "Malta"},                                     // Malta
        {0x02, "Port Region"},                               // PortRegion
        {0x03, "Gozo and Comino"},                           // GozoAndComino
        {0x03, "Gozo Region"},                               // GozoRegion
        {0x04, "Eastern Region"},                            // EasternRegion
        {0x05, "Northern Region"},                           // NorthernRegion
        {0x06, "Southern Region"},                           // SouthernRegion
        {0x07, "Western Region"},                            // WesternRegion
        {0x01, "Montenegro"},                                // Default
        {0x02, "Podgorica"},                                 // Podgorica
        {0x03, "Andrijevica"},                               // Andrijevica
        {0x04, "Bar"},                                       // Bar
        {0x05, "Berane"},                                    // Berane
        {0x06, "Bijelo Polje"},                              // BijeloPolje
        {0x07, "Budva"},                                     // Budva
        {0x08, "Cetinje"},                                   // Cetinje
        {0x09, "Danilovgrad"},                               // Danilovgrad
        {0x0A, "Herceg Novi"},                               // HercegNovi
        {0x0B, "Kolasin"},                                   // Kolasin
        {0x0C, "Kotor"},                                     // Kotor
        {0x0D, "Mojkovac"},                                  // Mojkovac
        {0x0E, "Niksic"},                                    // Niksic
        {0x0F, "Plav"},                                      // Plav
        {0x10, "Plužine"},                                   // Pluzine
        {0x11, "Pljevlja"},                                  // Pljevlja
        {0x12, "Rozaje"},                                    // Rozaje
        {0x13, "Šavnik"},                                    // Savnik
        {0x14, "Tivat"},                                     // Tivat
        {0x15, "Ulcinj"},                                    // Ulcinj
        {0x16, "Zabljak"},                                   // Zabljak
        {0x01, "Mozambique"},                                // Default
        {0x02, "Maputo (City)"},                             // MaputoCity
        {0x03, "Maputo (Province)"},                         // MaputoProvince
        {0x04, "Cabo Delgado"},                              // CaboDelgado
        {0x05, "Gaza"},                                      // Gaza
        {0x06, "Inhambane"},                                 // Inhambane
        {0x07, "Manica"},                                    // Manica
        {0x08, "Nampula"},                                   // Nampula
        {0x09, "Niassa"},                                    // Niassa
        {0x0A, "Sofala"},                                    // Sofala
        {0x0B, "Tete"},                                      // Tete
        {0x0C, "Zambezia"},                                  // Zambezia
        {0x01, "Namibia"},                                   // Default
        {0x02, "Khomas"},                                    // Khomas
        {0x03, "Caprivi"},                                   // Caprivi
        {0x04, "Erongo"},                                    // Erongo
        {0x05, "Hardap"},                                    // Hardap
        {0x06, "Karas"},                                     // Karas
        {0x07, "Okavango"},                                  // Okavango
        {0x08, "Kunene"},                                    // Kunene
        {0x09, "Ohangwena"},                                 // Ohangwena
        {0x0A, "Omaheke"},                                   // Omaheke
        {0x0B, "Omusati"},                                   // Omusati
        {0x0C, "Oshana"},                                    // Oshana
        {0x0D, "Oshikoto"},                                  // Oshikoto
        {0x0E, "Otjozondjupa"},                              // Otjozondjupa
        {0x01, "Netherlands"},                               // Default
        {0x02, "North Holland"},                             // NorthHolland
        {0x03, "Drenthe"},                                   // Drenthe
        {0x04, "Flevoland"},                                 // Flevoland
        {0x05, "Friesland"},                                 // Friesland
        {0x05, "Fryslân"},                                   // Fryslan
        {0x06, "Gelderland"},                                // Gelderland
        {0x07, "Groningen"},                                 // Groningen
        {0x08, "Limburg"},                                   // Limburg
        {0x09, "North Brabant"},                             // NorthBrabant
        {0x0A, "Overijssel"},                                // Overijssel
        {0x0B, "South Holland"},                             // SouthHolland
        {0x0C, "Utrecht"},                                   // Utrecht
        {0x0D, "Zeeland"},                                   // Zeeland
        {0x01, "New Zealand"},                               // Default
        {0x02, "Wellington"},                                // Wellington
        {0x03, "Auckland"},                                  // Auckland
        {0x04, "Bay of Plenty"},                             // BayOfPlenty
        {0x05, "Canterbury"},                                // Canterbury
        {0x06, "Otago"},                                     // Otago
        {0x07, "Hawke's Bay"},                               // HawkeSBay
        {0x08, "Manawatu-Wanganui"},                         // ManawatuWanganui
        {0x09, "Nelson"},                                    // Nelson
        {0x0A, "Northland"},                                 // Northland
        {0x0B, "Rotorua"},                                   // Rotorua
        {0x0C, "Southland"},                                 // Southland
        {0x0D, "Taranaki"},                                  // Taranaki
        {0x0E, "Waikato"},                                   // Waikato
        {0x0F, "Cook Islands"},                              // CookIslands
        {0x10, "Niue"},                                      // Niue
        {0x11, "Tokelau"},                                   // Tokelau
        {0x12, "Ross Dependency"},                           // RossDependency
        {0x01, "Norway"},                                    // Default
        {0x02, "Østlandet"},                                 // Ostlandet
        {0x02, "Oslo"},                                      // Oslo
        {0x03, "Nord-Norge"},                                // NordNorge
        {0x03, "Troms"},                                     // Troms
        {0x04, "Trøndelag"},                                 // Trondelag
        {0x04, "Trööndelage"},                               // Troondelage
        {0x05, "Vestlandet"},                                // Vestlandet
        {0x05, "Vestland"},                                  // Vestland
        {0x06, "Sørlandet"},                                 // Sorlandet
        {0x06, "Agder"},                                     // Agder
        {0x07, "Bear Island"},                               // BearIsland
        {0x08, "Bouvet Island"},                             // BouvetIsland
        {0x09, "Jan Mayen"},                                 // JanMayen
        {0x0A, "Peter I Island"},                            // PeterIIsland
        {0x0B, "Queen Maud Land"},                           // QueenMaudLand
        {0x0C, "Svalbard"},                                  // Svalbard
        {0x0D, "Rogaland"},                                  // Rogaland
        {0x0E, "Møre og Romsdal"},                           // MoreOgRomsdal
        {0x0F, "Nordland"},                                  // Nordland
        {0x10, "Østfold"},                                   // Ostfold
        {0x11, "Akershus"},                                  // Akershus
        {0x12, "Buskerud"},                                  // Buskerud
        {0x13, "Innlandet"},                                 // Innlandet
        {0x14, "Vestfold"},                                  // Vestfold
        {0x15, "Telemark"},                                  // Telemark
        {0x16, "Finnmark"},                                  // Finnmark
        {0x01, "Poland"},                                    // Default
        {0x02, "Masovia"},                                   // Masovia
        {0x03, "Lower Silesia"},                             // LowerSilesia
        {0x04, "Kuyavia-Pomerania"},                         // KuyaviaPomerania
        {0x05, "Lodz"},                                      // Lodz
        {0x06, "Lublin"},                                    // Lublin
        {0x07, "Lubusz"},                                    // Lubusz
        {0x08, "Lesser Poland"},                             // LesserPoland
        {0x09, "Opole"},                                     // Opole
        {0x0A, "Subcarpathia"},                              // Subcarpathia
        {0x0B, "Podlasie"},                                  // Podlasie
        {0x0C, "Pomerania"},                                 // Pomerania
        {0x0D, "Silesia"},                                   // Silesia
        {0x0E, "Swietokrzyskie"},                            // Swietokrzyskie
        {0x0F, "Warmia-Masuria"},                            // WarmiaMasuria
        {0x10, "Greater Poland"},                            // GreaterPoland
        {0x11, "Western Pomerania"},                         // WesternPomerania
        {0x01, "Portugal"},                                  // Default
        {0x02, "Lisbon"},                                    // Lisbon
        {0x03, "Alentejo"},                                  // Alentejo
        {0x03, "Évora"},                                     // Evora
        {0x04, "Algarve"},                                   // Algarve
        {0x04, "Faro"},                                      // Faro
        {0x05, "Centro"},                                    // Centro
        {0x05, "Coimbra"},                                   // Coimbra
        {0x06, "Norte"},                                     // Norte
        {0x06, "Porto"},                                     // Porto
        {0x07, "Madeira"},                                   // Madeira
        {0x08, "Azores"},                                    // Azores
        {0x08, "Açores"},                                    // Acores
        {0x09, "Aveiro"},                                    // Aveiro
        {0x0A, "Beja"},                                      // Beja
        {0x0B, "Braga"},                                     // Braga
        {0x0C, "Bragança"},                                  // Braganca
        {0x0D, "Castelo Branco"},                            // CasteloBranco
        {0x0E, "Guarda"},                                    // Guarda
        {0x0F, "Leiria"},                                    // Leiria
        {0x10, "Portalegre"},                                // Portalegre
        {0x11, "Santarém"},                                  // Santarem
        {0x12, "Setúbal"},                                   // Setubal
        {0x13, "Viana do Castelo"},                          // VianaDoCastelo
        {0x14, "Vila Real"},                                 // VilaReal
        {0x15, "Viseu"},                                     // Viseu
        {0x01, "Romania"},                                   // Default
        {0x02, "Bucharest"},                                 // Bucharest
        {0x03, "Alba"},                                      // Alba
        {0x04, "Arad"},                                      // Arad
        {0x05, "Arges"},                                     // Arges
        {0x06, "Bacau"},                                     // Bacau
        {0x07, "Bihor"},                                     // Bihor
        {0x08, "Bistrita-Nasaud"},                           // BistritaNasaud
        {0x09, "Botosani"},                                  // Botosani
        {0x0A, "Braila"},                                    // Braila
        {0x0B, "Brasov"},                                    // Brasov
        {0x0C, "Buzau"},                                     // Buzau
        {0x0D, "Calarasi"},                                  // Calarasi
        {0x0E, "Caras-Severin"},                             // CarasSeverin
        {0x0F, "Cluj"},                                      // Cluj
        {0x10, "Constanta"},                                 // Constanta
        {0x11, "Covasna"},                                   // Covasna
        {0x12, "Dâmbovita"},                                 // Dambovita
        {0x13, "Dolj"},                                      // Dolj
        {0x14, "Galati"},                                    // Galati
        {0x15, "Giurgiu"},                                   // Giurgiu
        {0x16, "Gorj"},                                      // Gorj
        {0x17, "Harghita"},                                  // Harghita
        {0x18, "Hunedoara"},                                 // Hunedoara
        {0x19, "Ialomita"},                                  // Ialomita
        {0x1A, "Iasi"},                                      // Iasi
        {0x1B, "Ilfov"},                                     // Ilfov
        {0x1C, "Maramures"},                                 // Maramures
        {0x1D, "Mehedinti"},                                 // Mehedinti
        {0x1E, "Mures"},                                     // Mures
        {0x1F, "Neamt"},                                     // Neamt
        {0x20, "Olt"},                                       // Olt
        {0x21, "Prahova"},                                   // Prahova
        {0x22, "Salaj"},                                     // Salaj
        {0x23, "Satu Mare"},                                 // SatuMare
        {0x24, "Sibiu"},                                     // Sibiu
        {0x25, "Suceava"},                                   // Suceava
        {0x26, "Teleorman"},                                 // Teleorman
        {0x27, "Timis"},                                     // Timis
        {0x28, "Tulcea"},                                    // Tulcea
        {0x29, "Vâlcea"},                                    // Valcea
        {0x2A, "Vaslui"},                                    // Vaslui
        {0x2B, "Vrancea"},                                   // Vrancea
        {0x01, "Russia"},                                    // Default
        {0x02, "Central Federal District"},                  // CentralFederalDistrict
        {0x02, "Moscow"},                                    // Moscow
        {0x03, "Far Eastern Federal District"},              // FarEasternFederalDistrict
        {0x03, "Khabarovsk Krai"},                           // KhabarovskKrai
        {0x04, "Northwestern Federal District"},             // NorthwesternFederalDistrict
        {0x04, "Saint Petersburg"},                          // SaintPetersburg
        {0x05, "Siberian Federal District"},                 // SiberianFederalDistrict
        {0x05, "Novosibirsk Oblast"},                        // NovosibirskOblast
        {0x06, "Southern Federal District"},                 // SouthernFederalDistrict
        {0x06, "Rostov Oblast"},                             // RostovOblast
        {0x07, "Urals Federal District"},                    // UralsFederalDistrict
        {0x07, "Sverdlovsk Oblast"},                         // SverdlovskOblast
        {0x08, "Volga Federal District"},                    // VolgaFederalDistrict
        {0x08, "Nizhny Novgorod Oblast"},                    // NizhnyNovgorodOblast
        {0x09, "Adygea"},                                    // Adygea
        {0x0A, "Bashkortostan"},                             // Bashkortostan
        {0x0B, "Buryatia"},                                  // Buryatia
        {0x0C, "Altai Republic"},                            // AltaiRepublic
        {0x0D, "Dagestan"},                                  // Dagestan
        {0x0E, "Ingushetia"},                                // Ingushetia
        {0x0F, "Kabardino-Balkaria"},                        // KabardinoBalkaria
        {0x10, "Kalmykia"},                                  // Kalmykia
        {0x11, "Karachay-Cherkessia"},                       // KarachayCherkessia
        {0x12, "Karelia"},                                   // Karelia
        {0x13, "Komi Republic"},                             // KomiRepublic
        {0x14, "Mari El"},                                   // MariEl
        {0x15, "Mordovia"},                                  // Mordovia
        {0x16, "Sakha"},                                     // Sakha
        {0x17, "North Ossetia"},                             // NorthOssetia
        {0x18, "Tatarstan"},                                 // Tatarstan
        {0x19, "Tuva"},                                      // Tuva
        {0x1A, "Udmurtia"},                                  // Udmurtia
        {0x1B, "Khakassia"},                                 // Khakassia
        {0x1C, "Chechnya"},                                  // Chechnya
        {0x1D, "Chuvashia"},                                 // Chuvashia
        {0x1E, "Altai Krai"},                                // AltaiKrai
        {0x1F, "Krasnodar Krai"},                            // KrasnodarKrai
        {0x20, "Krasnoyarsk Krai"},                          // KrasnoyarskKrai
        {0x21, "Primorsky Krai"},                            // PrimorskyKrai
        {0x22, "Stavropol Krai"},                            // StavropolKrai
        {0x23, "Amur Oblast"},                               // AmurOblast
        {0x24, "Arkhangelsk Oblast"},                        // ArkhangelskOblast
        {0x25, "Astrakhan Oblast"},                          // AstrakhanOblast
        {0x26, "Belgorod Oblast"},                           // BelgorodOblast
        {0x27, "Bryansk Oblast"},                            // BryanskOblast
        {0x28, "Vladimir Oblast"},                           // VladimirOblast
        {0x29, "Volgograd Oblast"},                          // VolgogradOblast
        {0x2A, "Vologda Oblast"},                            // VologdaOblast
        {0x2B, "Voronezh Oblast"},                           // VoronezhOblast
        {0x2C, "Ivanovo Oblast"},                            // IvanovoOblast
        {0x2D, "Irkutsk Oblast"},                            // IrkutskOblast
        {0x2E, "Kaliningrad Oblast"},                        // KaliningradOblast
        {0x2F, "Kaluga Oblast"},                             // KalugaOblast
        {0x30, "Kamchatka Krai"},                            // KamchatkaKrai
        {0x31, "Kemerovo Oblast"},                           // KemerovoOblast
        {0x32, "Kirov Oblast"},                              // KirovOblast
        {0x33, "Kostroma Oblast"},                           // KostromaOblast
        {0x34, "Kurgan Oblast"},                             // KurganOblast
        {0x35, "Kursk Oblast"},                              // KurskOblast
        {0x36, "Leningrad Oblast"},                          // LeningradOblast
        {0x37, "Lipetsk Oblast"},                            // LipetskOblast
        {0x38, "Magadan Oblast"},                            // MagadanOblast
        {0x39, "Moscow Oblast"},                             // MoscowOblast
        {0x3A, "Murmansk Oblast"},                           // MurmanskOblast
        {0x3B, "Novgorod Oblast"},                           // NovgorodOblast
        {0x3C, "Omsk Oblast"},                               // OmskOblast
        {0x3D, "Orenburg Oblast"},                           // OrenburgOblast
        {0x3E, "Oryol Oblast"},                              // OryolOblast
        {0x3F, "Penza Oblast"},                              // PenzaOblast
        {0x40, "Perm Krai"},                                 // PermKrai
        {0x41, "Pskov Oblast"},                              // PskovOblast
        {0x42, "Ryazan Oblast"},                             // RyazanOblast
        {0x43, "Samara Oblast"},                             // SamaraOblast
        {0x44, "Saratov Oblast"},                            // SaratovOblast
        {0x45, "Sakhalin Oblast"},                           // SakhalinOblast
        {0x46, "Smolensk Oblast"},                           // SmolenskOblast
        {0x47, "Tambov Oblast"},                             // TambovOblast
        {0x48, "Tver Oblast"},                               // TverOblast
        {0x49, "Tomsk Oblast"},                              // TomskOblast
        {0x4A, "Tula Oblast"},                               // TulaOblast
        {0x4B, "Tyumen Oblast"},                             // TyumenOblast
        {0x4C, "Ulyanovsk Oblast"},                          // UlyanovskOblast
        {0x4D, "Chelyabinsk Oblast"},                        // ChelyabinskOblast
        {0x4E, "Zabaykalsky Krai"},                          // ZabaykalskyKrai
        {0x4F, "Yaroslavl Oblast"},                          // YaroslavlOblast
        {0x50, "Jewish Autonomous Oblast"},                  // JewishAutonomousOblast
        {0x51, "Nenets Autonomous Okrug"},                   // NenetsAutonomousOkrug
        {0x52, "Khanty-Mansi Autonomous Okrug"},             // KhantyMansiAutonomousOkrug
        {0x53, "Chukotka Autonomous Okrug"},                 // ChukotkaAutonomousOkrug
        {0x54, "Yamalo-Nenets Autonomous Okrug"},            // YamaloNenetsAutonomousOkrug
        {0x01, "Serbia"},                                    // Default
        {0x02, "Central Serbia"},                            // CentralSerbia
        {0x03, "Vojvodina"},                                 // Vojvodina
        {0x04, "Kosovo & Metohija"},                         // KosovoAndMetohija
        {0x01, "Slovakia"},                                  // Default
        {0x02, "Bratislava"},                                // Bratislava
        {0x03, "Banská Bystrica"},                           // BanskaBystrica
        {0x04, "Košice"},                                    // Kosice
        {0x05, "Nitra"},                                     // Nitra
        {0x06, "Prešov"},                                    // Presov
        {0x07, "Trencín"},                                   // Trencin
        {0x08, "Trnava"},                                    // Trnava
        {0x09, "Žilina"},                                    // Zilina
        {0x01, "Slovenia"},                                  // Default
        {0x02, "Carniola"},                                  // Carniola
        {0x03, "Lower Styria"},                              // LowerStyria
        {0x04, "Prekmurje"},                                 // Prekmurje
        {0x05, "Slovenian Littoral"},                        // SlovenianLittoral
        {0x06, "Carinthia"},                                 // Carinthia
        {0x01, "South Africa"},                              // Default
        {0x02, "Gauteng"},                                   // Gauteng
        {0x03, "Western Cape"},                              // WesternCape
        {0x04, "Northern Cape"},                             // NorthernCape
        {0x05, "Eastern Cape"},                              // EasternCape
        {0x06, "KwaZulu-Natal"},                             // KwaZuluNatal
        {0x07, "Free State"},                                // FreeState
        {0x08, "North West"},                                // NorthWest
        {0x09, "Mpumalanga"},                                // Mpumalanga
        {0x0A, "Limpopo"},                                   // Limpopo
        {0x01, "Spain"},                                     // Default
        {0x02, "Madrid"},                                    // Madrid
        {0x03, "Andalusia"},                                 // Andalusia
        {0x04, "Aragon"},                                    // Aragon
        {0x05, "Principality of Asturias"},                  // PrincipalityOfAsturias
        {0x05, "Asturias"},                                  // Asturias
        {0x06, "Balearic Islands"},                          // BalearicIslands
        {0x07, "Canary Islands"},                            // CanaryIslands
        {0x08, "Cantabria"},                                 // Cantabria
        {0x09, "Castile-La Mancha"},                         // CastileLaMancha
        {0x0A, "Castilla y León"},                           // CastillaYLeon
        {0x0A, "Castile and León"},                          // CastileAndLeon
        {0x0B, "Catalonia"},                                 // Catalonia
        {0x0C, "Valencia"},                                  // Valencia
        {0x0C, "València"},                                  // ValenciaER13
        {0x0D, "Extremadura"},                               // Extremadura
        {0x0E, "Galicia"},                                   // Galicia
        {0x0F, "Murcia"},                                    // Murcia
        {0x10, "Navarre"},                                   // Navarre
        {0x11, "Basque Country"},                            // BasqueCountry
        {0x11, "Basque Autonomous Community"},               // BasqueAutonomousCommunity
        {0x12, "La Rioja"},                                  // LaRioja
        {0x13, "Ceuta"},                                     // Ceuta
        {0x14, "Melilla"},                                   // Melilla
        {0x15, "Seville"},                                   // Seville
        {0x16, "Almería"},                                   // Almeria
        {0x17, "Cádiz"},                                     // Cadiz
        {0x18, "Córdoba"},                                   // Cordoba
        {0x19, "Granada"},                                   // Granada
        {0x1A, "Huelva"},                                    // Huelva
        {0x1B, "Jaén"},                                      // Jaen
        {0x1C, "Málaga"},                                    // Malaga
        {0x1D, "Saragossa"},                                 // Saragossa
        {0x1E, "Huesca"},                                    // Huesca
        {0x1F, "Teruel"},                                    // Teruel
        {0x20, "Mallorca"},                                  // Mallorca
        {0x21, "Eivissa"},                                   // Eivissa
        {0x22, "Formentera"},                                // Formentera
        {0x23, "Menorca"},                                   // Menorca
        {0x24, "Araba"},                                     // Araba
        {0x25, "Biscay"},                                    // Biscay
        {0x26, "Gipuzkoa"},                                  // Gipuzkoa
        {0x27, "Gran Canaria"},                              // GranCanaria
        {0x28, "Tenerife"},                                  // Tenerife
        {0x29, "El Hierro"},                                 // ElHierro
        {0x2A, "La Palma"},                                  // LaPalma
        {0x2B, "La Gomera"},                                 // LaGomera
        {0x2C, "Fuerteventura"},                             // Fuerteventura
        {0x2D, "Lanzarote"},                                 // Lanzarote
        {0x2E, "Valladolid"},                                // Valladolid
        {0x2F, "Ávila"},                                     // Avila
        {0x30, "Burgos"},                                    // Burgos
        {0x31, "León"},                                      // Leon
        {0x32, "Palencia"},                                  // Palencia
        {0x33, "Salamanca"},                                 // Salamanca
        {0x34, "Segovia"},                                   // Segovia
        {0x35, "Soria"},                                     // Soria
        {0x36, "Zamora"},                                    // Zamora
        {0x37, "Toledo"},                                    // Toledo
        {0x38, "Albacete"},                                  // Albacete
        {0x39, "Ciudad Real"},                               // CiudadReal
        {0x3A, "Cuenca"},                                    // Cuenca
        {0x3B, "Guadalajara"},                               // Guadalajara
        {0x3C, "Barcelona"},                                 // Barcelona
        {0x3D, "Alt Pirineu"},                               // AltPirineu
        {0x3E, "Camp de Tarragona"},                         // CampDeTarragona
        {0x3F, "Central Catalonia"},                         // CentralCatalonia
        {0x40, "Girona"},                                    // Girona
        {0x41, "Ponent"},                                    // Ponent
        {0x42, "Penedès"},                                   // Penedes
        {0x43, "Terres de l'Ebre"},                          // TerresDeLEbre
        {0x44, "Aran Valley"},                               // AranValley
        {0x45, "Badajoz"},                                   // Badajoz
        {0x46, "Cáceres"},                                   // Caceres
        {0x47, "Coruña"},                                    // Coruna
        {0x48, "Lugo"},                                      // Lugo
        {0x49, "Ourense"},                                   // Ourense
        {0x4A, "Pontevedra"},                                // Pontevedra
        {0x4B, "Túria-Xúquer Region"},                       // TuriaXuquerRegion
        {0x4C, "Northern Valencian Country"},                // NorthernValencianCountry
        {0x4D, "Inland Valencian Country"},                  // InlandValencianCountry
        {0x4E, "Central Valencian Country"},                 // CentralValencianCountry
        {0x4F, "Southern Valencian Country"},                // SouthernValencianCountry
        {0x01, "Eswatini"},                                  // Default
        {0x02, "Hhohho"},                                    // Hhohho
        {0x03, "Lubombo"},                                   // Lubombo
        {0x04, "Manzini"},                                   // Manzini
        {0x05, "Shiselweni"},                                // Shiselweni
        {0x01, "Sweden"},                                    // Default
        {0x02, "Stockholm County"},                          // StockholmCounty
        {0x03, "Skåne County"},                              // SkaneCounty
        {0x04, "Västra Götaland County"},                    // VastraGotalandCounty
        {0x05, "Östergötland County"},                       // OstergotlandCounty
        {0x06, "Södermanland County"},                       // SodermanlandCounty
        {0x07, "Värmland County"},                           // VarmlandCounty
        {0x08, "Uppsala County"},                            // UppsalaCounty
        {0x09, "Gävleborg County"},                          // GavleborgCounty
        {0x0A, "Västerbotten County"},                       // VasterbottenCounty
        {0x0B, "Norrbotten County"},                         // NorrbottenCounty
        {0x0C, "Gotland Island"},                            // GotlandIsland
        {0x0D, "Jämtland County"},                           // JamtlandCounty
        {0x0E, "Dalarna County"},                            // DalarnaCounty
        {0x0F, "Blekinge County"},                           // BlekingeCounty
        {0x10, "Örebro County"},                             // OrebroCounty
        {0x11, "Västernorrland County"},                     // VasternorrlandCounty
        {0x12, "Jönköping County"},                          // JonkopingCounty
        {0x13, "Kronoberg County"},                          // KronobergCounty
        {0x14, "Kalmar County"},                             // KalmarCounty
        {0x15, "Västmanland County"},                        // VastmanlandCounty
        {0x16, "Halland County"},                            // HallandCounty
        {0x01, "Switzerland"},                               // Default
        {0x02, "Bern"},                                      // Bern
        {0x03, "Appenzell"},                                 // Appenzell
        {0x04, "Aargau"},                                    // Aargau
        {0x05, "Basel-City"},                                // BaselCity
        {0x06, "Fribourg"},                                  // Fribourg
        {0x07, "Geneva"},                                    // Geneva
        {0x08, "Glarus"},                                    // Glarus
        {0x09, "Graubünden"},                                // Graubunden
        {0x0A, "Jura"},                                      // Jura
        {0x0B, "Luzern"},                                    // Luzern
        {0x0C, "Neuchâtel"},                                 // Neuchatel
        {0x0D, "Obwalden"},                                  // Obwalden
        {0x0E, "St. Gallen"},                                // StGallen
        {0x0F, "Schaffhausen"},                              // Schaffhausen
        {0x10, "Schwyz"},                                    // Schwyz
        {0x11, "Solothurn"},                                 // Solothurn
        {0x12, "Thurgau"},                                   // Thurgau
        {0x13, "Ticino"},                                    // Ticino
        {0x14, "Uri"},                                       // Uri
        {0x15, "Valais"},                                    // Valais
        {0x16, "Vaud"},                                      // Vaud
        {0x17, "Zug"},                                       // Zug
        {0x18, "Zürich"},                                    // Zurich
        {0x01, "Turkey"},                                    // Default
        {0x02, "Ankara"},                                    // Ankara
        {0x03, "Istanbul"},                                  // Istanbul
        {0x04, "Izmir"},                                     // Izmir
        {0x05, "Bursa"},                                     // Bursa
        {0x06, "Adana"},                                     // Adana
        {0x07, "Gaziantep"},                                 // Gaziantep
        {0x08, "Konya"},                                     // Konya
        {0x09, "Antalya"},                                   // Antalya
        {0x0A, "Diyarbakir"},                                // Diyarbakir
        {0x0B, "Mersin"},                                    // Mersin
        {0x0C, "Kayseri"},                                   // Kayseri
        {0x0D, "Eskisehir"},                                 // Eskisehir
        {0x0E, "Sanliurfa"},                                 // Sanliurfa
        {0x0F, "Malatya"},                                   // Malatya
        {0x10, "Erzurum"},                                   // Erzurum
        {0x11, "Samsun"},                                    // Samsun
        {0x12, "Van"},                                       // Van
        {0x13, "Kahramanmaras"},                             // Kahramanmaras
        {0x14, "Denizli"},                                   // Denizli
        {0x15, "Batman"},                                    // Batman
        {0x16, "Elazig"},                                    // Elazig
        {0x17, "Sakarya"},                                   // Sakarya
        {0x18, "Kocaeli"},                                   // Kocaeli
        {0x19, "Sivas"},                                     // Sivas
        {0x1A, "Manisa"},                                    // Manisa
        {0x1B, "Trabzon"},                                   // Trabzon
        {0x1C, "Balikesir"},                                 // Balikesir
        {0x1D, "Adiyaman"},                                  // Adiyaman
        {0x1E, "Tekirdag"},                                  // Tekirdag
        {0x1F, "Kirikkale"},                                 // Kirikkale
        {0x20, "Osmaniye"},                                  // Osmaniye
        {0x21, "Kütahya"},                                   // Kutahya
        {0x22, "Corum"},                                     // Corum
        {0x23, "Isparta"},                                   // Isparta
        {0x24, "Aydin"},                                     // Aydin
        {0x25, "Hatay"},                                     // Hatay
        {0x26, "Mardin"},                                    // Mardin
        {0x27, "Aksaray"},                                   // Aksaray
        {0x28, "Afyonkarahisar"},                            // Afyonkarahisar
        {0x29, "Tokat"},                                     // Tokat
        {0x2A, "Edirne"},                                    // Edirne
        {0x2B, "Karaman"},                                   // Karaman
        {0x2C, "Ordu"},                                      // Ordu
        {0x2D, "Siirt"},                                     // Siirt
        {0x2E, "Erzincan"},                                  // Erzincan
        {0x2F, "Cankiri"},                                   // Cankiri
        {0x30, "Zonguldak"},                                 // Zonguldak
        {0x31, "Yozgat"},                                    // Yozgat
        {0x32, "Usak"},                                      // Usak
        {0x33, "Northern Cyprus"},                           // NorthernCyprus
        {0x01, "United Kingdom"},                            // Default
        {0x02, "England"},                                   // England
        {0x03, "Isle of Man"},                               // IsleOfMan
        {0x04, "Scotland"},                                  // Scotland
        {0x05, "Wales"},                                     // Wales
        {0x06, "Northern Ireland"},                          // NorthernIreland
        {0x07, "Greater London"},                            // GreaterLondon
        {0x07, "London"},                                    // London
        {0x08, "East Midlands"},                             // EastMidlands
        {0x08, "Nottinghamshire"},                           // Nottinghamshire
        {0x09, "East of England"},                           // EastOfEngland
        {0x09, "Norfolk"},                                   // Norfolk
        {0x0A, "North East"},                                // NorthEast
        {0x0A, "Tyne and Wear"},                             // TyneAndWear
        {0x0B, "North West"},                                // NorthWest
        {0x0B, "Manchester"},                                // Manchester
        {0x0C, "South East"},                                // SouthEast
        {0x0C, "Hampshire"},                                 // Hampshire
        {0x0D, "South West"},                                // SouthWest
        {0x0D, "Bristol"},                                   // Bristol
        {0x0E, "West Midlands"},                             // WestMidlands
        {0x0F, "Yorkshire and the Humber"},                  // YorkshireAndTheHumber
        {0x0F, "West Yorkshire"},                            // WestYorkshire
        {0x10, "Akrotiri and Dhekelia"},                     // AkrotiriAndDhekelia
        {0x11, "Anguilla"},                                  // Anguilla
        {0x12, "Bailiwick of Guernsey"},                     // BailiwickOfGuernsey
        {0x13, "Bailiwick of Jersey"},                       // BailiwickOfJersey
        {0x14, "Bermuda"},                                   // Bermuda
        {0x15, "British Antarctic Territory"},               // BritishAntarcticTerritory
        {0x16, "British Indian Ocean Territory"},            // BritishIndianOceanTerritory
        {0x17, "British Virgin Islands"},                    // BritishVirginIslands
        {0x18, "Cayman Islands"},                            // CaymanIslands
        {0x19, "Falkland Islands"},                          // FalklandIslands
        {0x1A, "Gibraltar"},                                 // Gibraltar
        {0x1B, "Montserrat"},                                // Montserrat
        {0x1C, "Pitcairn Islands"},                          // PitcairnIslands
        {0x1D, "Saint Helena, Ascension and Tristan da Cunha"}, // SaintHelenaAscensionAndTristanDaCunha
        {0x1E, "South Georgia and the South Sandwich Islands"}, // SouthGeorgiaAndTheSouthSandwichIslands
        {0x1F, "Turks and Caicos Islands"},                     // TurksAndCaicosIslands
        {0x20, "Bedfordshire"},                                 // Bedfordshire
        {0x21, "Berkshire"},                                    // Berkshire
        {0x22, "Buckinghamshire"},                              // Buckinghamshire
        {0x23, "Cambridgeshire"},                               // Cambridgeshire
        {0x24, "Cheshire"},                                     // Cheshire
        {0x25, "Cornwall"},                                     // Cornwall
        {0x26, "Cumbria"},                                      // Cumbria
        {0x27, "Derbyshire"},                                   // Derbyshire
        {0x28, "Devon"},                                        // Devon
        {0x29, "Dorset"},                                       // Dorset
        {0x2A, "Durham"},                                       // Durham
        {0x2B, "Essex"},                                        // Essex
        {0x2C, "Gloucestershire"},                              // Gloucestershire
        {0x2D, "Herefordshire"},                                // Herefordshire
        {0x2E, "Hertfordshire"},                                // Hertfordshire
        {0x2F, "Isle of Wight"},                                // IsleOfWight
        {0x30, "Kent"},                                         // Kent
        {0x31, "Lancashire"},                                   // Lancashire
        {0x32, "Leicestershire"},                               // Leicestershire
        {0x33, "Lincolnshire"},                                 // Lincolnshire
        {0x34, "Merseyside"},                                   // Merseyside
        {0x36, "Northamptonshire"},                             // Northamptonshire
        {0x37, "Northumberland"},                               // Northumberland
        {0x38, "Oxfordshire"},                                  // Oxfordshire
        {0x39, "Rutland"},                                      // Rutland
        {0x3A, "Shropshire"},                                   // Shropshire
        {0x3B, "Somerset"},                                     // Somerset
        {0x3C, "Staffordshire"},                                // Staffordshire
        {0x3D, "Suffolk"},                                      // Suffolk
        {0x3E, "Surrey"},                                       // Surrey
        {0x3F, "East Sussex"},                                  // EastSussex
        {0x40, "West Sussex"},                                  // WestSussex
        {0x41, "Warwickshire"},                                 // Warwickshire
        {0x42, "Wiltshire"},                                    // Wiltshire
        {0x43, "Worcestershire"},                               // Worcestershire
        {0x44, "East Yorkshire"},                               // EastYorkshire
        {0x45, "North Yorkshire"},                              // NorthYorkshire
        {0x46, "South Yorkshire"},                              // SouthYorkshire
        {0x47, "Edinburgh"},                                    // Edinburgh
        {0x48, "Aberdeen"},                                     // Aberdeen
        {0x49, "Aberdeenshire"},                                // Aberdeenshire
        {0x4A, "Angus"},                                        // Angus
        {0x4B, "Argyll and Bute"},                              // ArgyllAndBute
        {0x4C, "Clackmannanshire"},                             // Clackmannanshire
        {0x4D, "Dumfries and Galloway"},                        // DumfriesAndGalloway
        {0x4E, "Dundee"},                                       // Dundee
        {0x4F, "East Ayrshire"},                                // EastAyrshire
        {0x50, "East Dunbartonshire"},                          // EastDunbartonshire
        {0x51, "East Lothian"},                                 // EastLothian
        {0x52, "East Renfrewshire"},                            // EastRenfrewshire
        {0x53, "Falkirk"},                                      // Falkirk
        {0x54, "Fife"},                                         // Fife
        {0x55, "Glasgow"},                                      // Glasgow
        {0x56, "Highland"},                                     // Highland
        {0x57, "Inverclyde"},                                   // Inverclyde
        {0x58, "Midlothian"},                                   // Midlothian
        {0x59, "Moray"},                                        // Moray
        {0x5A, "Na h-Eileanan Siar"},                           // NaHEileananSiar
        {0x5B, "North Ayrshire"},                               // NorthAyrshire
        {0x5C, "North Lanarkshire"},                            // NorthLanarkshire
        {0x5D, "Orkney"},                                       // Orkney
        {0x5E, "Perth and Kinross"},                            // PerthAndKinross
        {0x5F, "Renfrewshire"},                                 // Renfrewshire
        {0x60, "Scottish Borders"},                             // ScottishBorders
        {0x61, "Shetland"},                                     // Shetland
        {0x62, "South Ayrshire"},                               // SouthAyrshire
        {0x63, "South Lanarkshire"},                            // SouthLanarkshire
        {0x64, "Stirling"},                                     // Stirling
        {0x65, "West Dunbartonshire"},                          // WestDunbartonshire
        {0x66, "West Lothian"},                                 // WestLothian
        {0x67, "Cardiff"},                                      // Cardiff
        {0x68, "Anglesey"},                                     // Anglesey
        {0x69, "Blaenau Gwent"},                                // BlaenauGwent
        {0x6A, "Bridgend"},                                     // Bridgend
        {0x6B, "Caerphilly"},                                   // Caerphilly
        {0x6C, "Carmarthenshire"},                              // Carmarthenshire
        {0x6D, "Ceredigion"},                                   // Ceredigion
        {0x6E, "Conwy"},                                        // Conwy
        {0x6F, "Denbighshire"},                                 // Denbighshire
        {0x70, "Flintshire"},                                   // Flintshire
        {0x71, "Gwynedd"},                                      // Gwynedd
        {0x72, "Merthyr Tydfil"},                               // MerthyrTydfil
        {0x73, "Monmouthshire"},                                // Monmouthshire
        {0x74, "Neath Port Talbot"},                            // NeathPortTalbot
        {0x75, "Newport"},                                      // Newport
        {0x76, "Pembrokeshire"},                                // Pembrokeshire
        {0x77, "Powys"},                                        // Powys
        {0x78, "Rhondda Cynon Taf"},                            // RhonddaCynonTaf
        {0x79, "Swansea"},                                      // Swansea
        {0x7A, "Torfaen"},                                      // Torfaen
        {0x7B, "Vale of Glamorgan"},                            // ValeOfGlamorgan
        {0x7C, "Wrexham"},                                      // Wrexham
        {0x7D, "Antrim"},                                       // Antrim
        {0x7E, "Armagh"},                                       // Armagh
        {0x7F, "Derry"},                                        // Derry
        {0x80, "Down"},                                         // Down
        {0x81, "Fermanagh"},                                    // Fermanagh
        {0x82, "Tyrone"},                                       // Tyrone
        {0x01, "Zambia"},                                       // Default
        {0x02, "Lusaka Province"},                              // LusakaProvince
        {0x03, "Central Province"},                             // CentralProvince
        {0x04, "Copperbelt Province"},                          // CopperbeltProvince
        {0x05, "Eastern Province"},                             // EasternProvince
        {0x06, "Luapula Province"},                             // LuapulaProvince
        {0x07, "Northern Province"},                            // NorthernProvince
        {0x08, "North-Western Province"},                       // NorthWesternProvince
        {0x09, "Southern Province"},                            // SouthernProvince
        {0x0A, "Western Province"},                             // WesternProvince
        {0x01, "Zimbabwe"},                                     // Default
        {0x02, "Harare"},                                       // Harare
        {0x03, "Bulawayo"},                                     // Bulawayo
        {0x04, "Manicaland"},                                   // Manicaland
        {0x05, "Mashonaland Central"},                          // MashonalandCentral
        {0x06, "Mashonaland East"},                             // MashonalandEast
        {0x07, "Mashonaland West"},                             // MashonalandWest
        {0x08, "Masvingo"},                                     // Masvingo
        {0x09, "Matabeleland North"},                           // MatabelelandNorth
        {0x0A, "Matabeleland South"},                           // MatabelelandSouth
        {0x0B, "Midlands"},                                     // Midlands
        {0x01, "Azerbaijan"},                                   // Default
        {0x02, "Absheron"},                                     // Absheron
        {0x03, "Aran"},                                         // Aran
        {0x04, "Ganja-Qazakh"},                                 // GanjaQazakh
        {0x05, "Guba-Khachmaz"},                                // GubaKhachmaz
        {0x06, "Kalbajar-Lachin"},                              // KalbajarLachin
        {0x07, "Lankaran"},                                     // Lankaran
        {0x08, "Mountainous Shirvan"},                          // MountainousShirvan
        {0x09, "Nakhchivan"},                                   // Nakhchivan
        {0x0A, "Shaki-Zaqatala"},                               // ShakiZaqatala
        {0x0B, "Yukhari-Karabakh"},                             // YukhariKarabakh
        {0x01, "Mauritania"},                                   // Default
        {0x02, "Nouakchott"},                                   // Nouakchott
        {0x03, "Adrar Region"},                                 // AdrarRegion
        {0x04, "Assaba Region"},                                // AssabaRegion
        {0x05, "Brakna Region"},                                // BraknaRegion
        {0x06, "Dakhlet Nouadhibou Region"},                    // DakhletNouadhibouRegion
        {0x07, "Gorgol Region"},                                // GorgolRegion
        {0x08, "Guidimaka Region"},                             // GuidimakaRegion
        {0x09, "Hodh Ech Chargui Region"},                      // HodhEchCharguiRegion
        {0x0A, "Hodh El Gharbi Region"},                        // HodhElGharbiRegion
        {0x0B, "Inchiri Region"},                               // InchiriRegion
        {0x0C, "Tagant Region"},                                // TagantRegion
        {0x0D, "Tiris Zemmour Region"},                         // TirisZemmourRegion
        {0x0E, "Trarza Region"},                                // TrarzaRegion
        {0x01, "Mali"},                                         // Default
        {0x02, "Bamako"},                                       // Bamako
        {0x03, "Gao Region"},                                   // GaoRegion
        {0x04, "Kayes Region"},                                 // KayesRegion
        {0x05, "Kidal Region"},                                 // KidalRegion
        {0x06, "Koulikoro Region"},                             // KoulikoroRegion
        {0x07, "Ménaka Region"},                                // MenakaRegion
        {0x08, "Mopti Region"},                                 // MoptiRegion
        {0x09, "Ségou Region"},                                 // SegouRegion
        {0x0A, "Sikasso Region"},                               // SikassoRegion
        {0x0B, "Taoudénit Region"},                             // TaoudenitRegion
        {0x0C, "Tombouctou Region"},                            // TombouctouRegion
        {0x01, "Niger"},                                        // Default
        {0x02, "Niamey"},                                       // Niamey
        {0x03, "Agadez Region"},                                // AgadezRegion
        {0x04, "Diffa Region"},                                 // DiffaRegion
        {0x05, "Dosso Region"},                                 // DossoRegion
        {0x06, "Maradi Region"},                                // MaradiRegion
        {0x07, "Tahoua Region"},                                // TahouaRegion
        {0x08, "Tillabéri Region"},                             // TillaberiRegion
        {0x09, "Zinder Region"},                                // ZinderRegion
        {0x01, "Chad"},                                         // Default
        {0x02, "N'Djamena"},                                    // NDjamena
        {0x03, "Bahr el Gazel"},                                // BahrElGazel
        {0x04, "Batha"},                                        // Batha
        {0x05, "Borkou"},                                       // Borkou
        {0x06, "Chari-Baguirmi"},                               // ChariBaguirmi
        {0x07, "Ennedi-Est"},                                   // EnnediEst
        {0x08, "Ennedi-Ouest"},                                 // EnnediOuest
        {0x09, "Guéra"},                                        // Guera
        {0x0A, "Hadjer-Lamis"},                                 // HadjerLamis
        {0x0B, "Kanem"},                                        // Kanem
        {0x0C, "Lac"},                                          // Lac
        {0x0D, "Logone Occidental"},                            // LogoneOccidental
        {0x0E, "Logone Oriental"},                              // LogoneOriental
        {0x0F, "Mandoul"},                                      // Mandoul
        {0x10, "Mayo-Kebbi Est"},                               // MayoKebbiEst
        {0x11, "Mayo-Kebbi Ouest"},                             // MayoKebbiOuest
        {0x12, "Moyen-Chari"},                                  // MoyenChari
        {0x13, "Ouaddaï"},                                      // Ouaddai
        {0x14, "Salamat"},                                      // Salamat
        {0x15, "Sila"},                                         // Sila
        {0x16, "Tandjilé"},                                     // Tandjile
        {0x17, "Tibesti"},                                      // Tibesti
        {0x18, "Wadi Fira"},                                    // WadiFira
        {0x01, "Sudan"},                                        // Default
        {0x02, "Khartoum"},                                     // Khartoum
        {0x03, "Al Qadarif"},                                   // AlQadarif
        {0x04, "Blue Nile"},                                    // BlueNile
        {0x05, "Central Darfur"},                               // CentralDarfur
        {0x06, "East Darfur"},                                  // EastDarfur
        {0x07, "Gezira"},                                       // Gezira
        {0x08, "Kassala"},                                      // Kassala
        {0x09, "North Darfur"},                                 // NorthDarfur
        {0x0A, "North Kordofan"},                               // NorthKordofan
        {0x0B, "Northern"},                                     // Northern
        {0x0C, "Red Sea"},                                      // RedSea
        {0x0D, "River Nile"},                                   // RiverNile
        {0x0E, "Sennar"},                                       // Sennar
        {0x0F, "South Darfur"},                                 // SouthDarfur
        {0x10, "South Kordofan"},                               // SouthKordofan
        {0x11, "West Darfur"},                                  // WestDarfur
        {0x12, "West Kordofan"},                                // WestKordofan
        {0x13, "White Nile"},                                   // WhiteNile
        {0x01, "Eritrea"},                                      // Default
        {0x02, "Central Region"},                               // CentralRegion
        {0x03, "Anseba Region"},                                // AnsebaRegion
        {0x04, "Gash-Barka Region"},                            // GashBarkaRegion
        {0x05, "Northern Red Sea Region"},                      // NorthernRedSeaRegion
        {0x06, "Southern Red Sea Region"},                      // SouthernRedSeaRegion
        {0x07, "Southern Region"},                              // SouthernRegion
        {0x01, "Djibouti"},                                     // Default
        {0x02, "Djibouti Region"},                              // DjiboutiRegion
        {0x03, "Ali Sabieh Region"},                            // AliSabiehRegion
        {0x04, "Arta Region"},                                  // ArtaRegion
        {0x05, "Dikhil Region"},                                // DikhilRegion
        {0x06, "Obock Region"},                                 // ObockRegion
        {0x07, "Tadjourah Region"},                             // TadjourahRegion
        {0x01, "Somalia"},                                      // Default
        {0x02, "Banaadir Region"},                              // BanaadirRegion
        {0x03, "Awdal Region"},                                 // AwdalRegion
        {0x04, "Bakool Region"},                                // BakoolRegion
        {0x05, "Bari Region"},                                  // BariRegion
        {0x06, "Bay Region"},                                   // BayRegion
        {0x07, "Galguduud Region"},                             // GalguduudRegion
        {0x08, "Gedo Region"},                                  // GedoRegion
        {0x09, "Hiran Region"},                                 // HiranRegion
        {0x0A, "Lower Juba Region"},                            // LowerJubaRegion
        {0x0B, "Lower Shebelle Region"},                        // LowerShebelleRegion
        {0x0C, "Middle Juba Region"},                           // MiddleJubaRegion
        {0x0D, "Middle Shebelle Region"},                       // MiddleShebelleRegion
        {0x0E, "Mudug Region"},                                 // MudugRegion
        {0x0F, "Nugal Region"},                                 // NugalRegion
        {0x10, "Sanaag Region"},                                // SanaagRegion
        {0x11, "Sool Region"},                                  // SoolRegion
        {0x12, "Togdheer Region"},                              // TogdheerRegion
        {0x13, "Woqooyi Galbeed Region"},                       // WoqooyiGalbeedRegion
        {0x01, "Andorra"},                                      // Default
        {0x02, "Andorra la Vella"},                             // AndorraLaVella
        {0x03, "Canillo"},                                      // Canillo
        {0x04, "Encamp"},                                       // Encamp
        {0x05, "La Massana"},                                   // LaMassana
        {0x06, "Ordino"},                                       // Ordino
        {0x07, "Sant Julià de Lòria"},                          // SantJuliaDeLoria
        {0x08, "Escaldes-Engordany"},                           // EscaldesEngordany
        {0x01, "Gibraltar"},                                    // Gibraltar
        {0x01, "Guernsey"},                                     // Guernsey
        {0x01, "Isle of Man"},                                  // IsleOfMan
        {0x01, "Jersey"},                                       // Jersey
        {0x01, "Monaco"},                                       // Monaco
        {0x01, "Taiwan"},                                       // Default
        {0x02, "Taipei City"},                                  // TaipeiCity
        {0x03, "Kaohsiung City"},                               // KaohsiungCity
        {0x04, "Keelung City"},                                 // KeelungCity
        {0x05, "Hsinchu City"},                                 // HsinchuCity
        {0x06, "Taichung City"},                                // TaichungCity
        {0x07, "Chiayi City"},                                  // ChiayiCity
        {0x08, "Tainan City"},                                  // TainanCity
        {0x09, "Taipei County"},                                // TaipeiCounty
        {0x0A, "Taoyuan County"},                               // TaoyuanCounty
        {0x0B, "HsinChu County"},                               // HsinChuCounty
        {0x0C, "Miaoli County"},                                // MiaoliCounty
        {0x0D, "Taichung County"},                              // TaichungCounty
        {0x0E, "Changhua County"},                              // ChanghuaCounty
        {0x0F, "Nantou County"},                                // NantouCounty
        {0x10, "Yunlin County"},                                // YunlinCounty
        {0x11, "Chiayi County"},                                // ChiayiCounty
        {0x12, "Tainan County"},                                // TainanCounty
        {0x13, "Kaohsiung County"},                             // KaohsiungCounty
        {0x14, "Pingtung County"},                              // PingtungCounty
        {0x15, "Yilan County"},                                 // YilanCounty
        {0x16, "Hualien County"},                               // HualienCounty
        {0x17, "Taitung County"},                               // TaitungCounty
        {0x18, "Penghu County"},                                // PenghuCounty
        {0x19, "Kinmen County"},                                // KinmenCounty
        {0x1A, "Lienchiang County"},                            // LienchiangCounty
        {0x01, "Cambodia"},                                     // Default
        {0x02, "Phnom Penh"},                                   // PhnomPenh
        {0x03, "Banteay Meanchey"},                             // BanteayMeanchey
        {0x04, "Battambang"},                                   // Battambang
        {0x05, "Kampong Cham"},                                 // KampongCham
        {0x06, "Kampong Chhnang"},                              // KampongChhnang
        {0x07, "Kampong Speu"},                                 // KampongSpeu
        {0x08, "Kampong Thom"},                                 // KampongThom
        {0x09, "Kampot"},                                       // Kampot
        {0x0A, "Kandal"},                                       // Kandal
        {0x0B, "Kep"},                                          // Kep
        {0x0C, "Koh Kong"},                                     // KohKong
        {0x0D, "Kratié"},                                       // Kratie
        {0x0E, "Mondulkiri"},                                   // Mondulkiri
        {0x0F, "Oddar Meanchey"},                               // OddarMeanchey
        {0x10, "Pailin"},                                       // Pailin
        {0x11, "Preah Sihanouk"},                               // PreahSihanouk
        {0x12, "Preah Vihear"},                                 // PreahVihear
        {0x13, "Prey Veng"},                                    // PreyVeng
        {0x14, "Pursat"},                                       // Pursat
        {0x15, "Ratanak Kiri"},                                 // RatanakKiri
        {0x16, "Siem Reap"},                                    // SiemReap
        {0x17, "Steung Treng"},                                 // SteungTreng
        {0x18, "Svay Rieng"},                                   // SvayRieng
        {0x19, "Takéo"},                                        // Takeo
        {0x1A, "Tboung Khmum"},                                 // TboungKhmum
        {0x01, "Laos"},                                         // Default
        {0x02, "Vientiane Prefecture"},                         // VientianePrefecture
        {0x03, "Attapeu"},                                      // Attapeu
        {0x04, "Bokeo"},                                        // Bokeo
        {0x05, "Bolikhamsai"},                                  // Bolikhamsai
        {0x06, "Champasak"},                                    // Champasak
        {0x07, "Hua Phan"},                                     // HuaPhan
        {0x08, "Khammouane"},                                   // Khammouane
        {0x09, "Luang Namtha"},                                 // LuangNamtha
        {0x0A, "Luang Prabang"},                                // LuangPrabang
        {0x0B, "Oudomxay"},                                     // Oudomxay
        {0x0C, "Phongsali"},                                    // Phongsali
        {0x0D, "Sayabouly"},                                    // Sayabouly
        {0x0E, "Salavan"},                                      // Salavan
        {0x0F, "Savannakhet"},                                  // Savannakhet
        {0x10, "Sekong"},                                       // Sekong
        {0x11, "Vientiane Province"},                           // VientianeProvince
        {0x12, "Xieng Khouang"},                                // XiengKhouang
        {0x13, "Xaisomboun Province"},                          // XaisombounProvince
        {0x01, "Mongolia"},                                     // Default
        {0x02, "Ulaanbaatar"},                                  // Ulaanbaatar
        {0x03, "Arkhangai Province"},                           // ArkhangaiProvince
        {0x04, "Bayan-Ölgii Province"},                         // BayanOlgiiProvince
        {0x05, "Bayankhongor Province"},                        // BayankhongorProvince
        {0x06, "Bulgan Province"},                              // BulganProvince
        {0x07, "Darkhan-Uul Province"},                         // DarkhanUulProvince
        {0x08, "Dornod Province"},                              // DornodProvince
        {0x09, "Dornogovi Province"},                           // DornogoviProvince
        {0x0A, "Dundgovi Province"},                            // DundgoviProvince
        {0x0B, "Govi-Altai Province"},                          // GoviAltaiProvince
        {0x0C, "Govisümber Province"},                          // GovisumberProvince
        {0x0D, "Khentii Province"},                             // KhentiiProvince
        {0x0E, "Khovd Province"},                               // KhovdProvince
        {0x0F, "Khövsgöl Province"},                            // KhovsgolProvince
        {0x10, "Ömnögovi Province"},                            // OmnogoviProvince
        {0x11, "Orkhon Province"},                              // OrkhonProvince
        {0x12, "Övörkhangai Province"},                         // OvorkhangaiProvince
        {0x13, "Selenge Province"},                             // SelengeProvince
        {0x14, "Sükhbaatar Province"},                          // SukhbaatarProvince
        {0x15, "Töv Province"},                                 // TovProvince
        {0x16, "Uvs Province"},                                 // UvsProvince
        {0x17, "Zavkhan Province"},                             // ZavkhanProvince
        {0x01, "Myanmar"},                                      // Default
        {0x02, "Naypyidaw Union Territory"},                    // NaypyidawUnionTerritory
        {0x03, "Ayeyarwady Region"},                            // AyeyarwadyRegion
        {0x04, "Bago Region"},                                  // BagoRegion
        {0x05, "Chin State"},                                   // ChinState
        {0x06, "Kachin State"},                                 // KachinState
        {0x07, "Kayah State"},                                  // KayahState
        {0x08, "Kayin State"},                                  // KayinState
        {0x09, "Magway Region"},                                // MagwayRegion
        {0x0A, "Mandalay Region"},                              // MandalayRegion
        {0x0B, "Mon State"},                                    // MonState
        {0x0C, "Rakhine State"},                                // RakhineState
        {0x0D, "Sagaing Region"},                               // SagaingRegion
        {0x0E, "Shan State"},                                   // ShanState
        {0x0F, "Tanintharyi Region"},                           // TanintharyiRegion
        {0x10, "Yangon Region"},                                // YangonRegion
        {0x01, "Nepal"},                                        // Default
        {0x02, "Province No. 3"},                               // ProvinceNo3
        {0x02, "Bagmati"},                                      // Bagmati
        {0x03, "Province No. 1"},                               // ProvinceNo1
        {0x03, "Koshi"},                                        // Koshi
        {0x04, "Province No. 2"},                               // ProvinceNo2
        {0x04, "Madhesh"},                                      // Madhesh
        {0x05, "Province No. 5"},                               // ProvinceNo5
        {0x05, "Lumbini"},                                      // Lumbini
        {0x06, "Gandaki Pradesh"},                              // GandakiPradesh
        {0x06, "Gandaki"},                                      // Gandaki
        {0x07, "Karnali Pradesh"},                              // KarnaliPradesh
        {0x07, "Karnali"},                                      // Karnali
        {0x08, "Sudurpashchim Pradesh"},                        // SudurpashchimPradesh
        {0x08, "Sudurpashchim"},                                // Sudurpashchim
        {0x01, "Vietnam"},                                      // Default
        {0x02, "Red River Delta"},                              // RedRiverDelta
        {0x03, "Central Highlands"},                            // CentralHighlands
        {0x04, "Mekong Delta"},                                 // MekongDelta
        {0x05, "North Central Coast"},                          // NorthCentralCoast
        {0x06, "Northeast"},                                    // Northeast
        {0x07, "Northwest"},                                    // Northwest
        {0x08, "South Central Coast"},                          // SouthCentralCoast
        {0x09, "Southeast"},                                    // Southeast
        {0x01, "North Korea"},                                  // Default
        {0x02, "Pyongyang"},                                    // Pyongyang
        {0x02, "Pyongyang Directly Governed City"},             // PyongyangDirectlyGovernedCity
        {0x03, "Chagang Province"},                             // ChagangProvince
        {0x03, "Chagang"},                                      // Chagang
        {0x04, "Kangwon Province"},                             // KangwonProvince
        {0x04, "North Kangwon"},                                // NorthKangwon
        {0x05, "North Hamgyong Province"},                      // NorthHamgyongProvince
        {0x05, "North Hamgyong"},                               // NorthHamgyong
        {0x06, "North Hwanghae Province"},                      // NorthHwanghaeProvince
        {0x06, "North Hwanghae"},                               // NorthHwanghae
        {0x07, "North Pyongan Province"},                       // NorthPyonganProvince
        {0x07, "North Pyongan"},                                // NorthPyongan
        {0x08, "Rason"},                                        // Rason
        {0x08, "Rason Special City"},                           // RasonSpecialCity
        {0x09, "Ryanggang Province"},                           // RyanggangProvince
        {0x09, "Ryanggang"},                                    // Ryanggang
        {0x0A, "South Hamgyong Province"},                      // SouthHamgyongProvince
        {0x0A, "South Hamgyong"},                               // SouthHamgyong
        {0x0B, "South Hwanghae Province"},                      // SouthHwanghaeProvince
        {0x0B, "South Hwanghae"},                               // SouthHwanghae
        {0x0C, "South Pyongan Province"},                       // SouthPyonganProvince
        {0x0C, "South Pyongan"},                                // SouthPyongan
        {0x0D, "Kaesong Special City"},                         // KaesongSpecialCity
        {0x0E, "Nampo Special City"},                           // NampoSpecialCity
        {0x01, "South Korea"},                                  // Default
        {0x02, "Seoul-teukbyeolsi"},                            // SeoulTeukbyeolsi
        {0x02, "Seoul"},                                        // Seoul
        {0x03, "Busan-gwangyeoksi"},                            // BusanGwangyeoksi
        {0x03, "Busan"},                                        // Busan
        {0x04, "Daegu-gwangyeoksi"},                            // DaeguGwangyeoksi
        {0x04, "Daegu"},                                        // Daegu
        {0x05, "Incheon-gwangyeoksi"},                          // IncheonGwangyeoksi
        {0x05, "Incheon"},                                      // Incheon
        {0x06, "Gwangju-gwangyeoksi"},                          // GwangjuGwangyeoksi
        {0x06, "Gwangju"},                                      // Gwangju
        {0x07, "Daejeon-gwangyeoksi"},                          // DaejeonGwangyeoksi
        {0x07, "Daejeon"},                                      // Daejeon
        {0x08, "Ulsan-gwangyeoksi"},                            // UlsanGwangyeoksi
        {0x08, "Ulsan"},                                        // Ulsan
        {0x09, "Gyeonggi-do"},                                  // GyeonggiDo
        {0x09, "Gyeonggi"},                                     // Gyeonggi
        {0x0A, "Gangwon-do"},                                   // GangwonDo
        {0x0A, "South Gangwon"},                                // SouthGangwon
        {0x0B, "Chungcheongbuk-do"},                            // ChungcheongbukDo
        {0x0B, "North Chungcheong"},                            // NorthChungcheong
        {0x0C, "Chungcheongnam-do"},                            // ChungcheongnamDo
        {0x0C, "South Chungcheong"},                            // SouthChungcheong
        {0x0D, "Jeollabuk-do"},                                 // JeollabukDo
        {0x0D, "North Jeolla"},                                 // NorthJeolla
        {0x0E, "Jeollanam-do"},                                 // JeollanamDo
        {0x0E, "South Jeolla"},                                 // SouthJeolla
        {0x0F, "Gyeongsangbuk-do"},                             // GyeongsangbukDo
        {0x0F, "North Gyeongsang"},                             // NorthGyeongsang
        {0x10, "Gyeongsangnam-do"},                             // GyeongsangnamDo
        {0x10, "South Gyeongsang"},                             // SouthGyeongsang
        {0x11, "Jeju-teukbyeoljachido"},                        // JejuTeukbyeoljachido
        {0x11, "Jeju"},                                         // Jeju
        {0x12, "Sejong"},                                       // Sejong
        {0x01, "Bangladesh"},                                   // Default
        {0x02, "Dhaka Division"},                               // DhakaDivision
        {0x03, "Barisal Division"},                             // BarisalDivision
        {0x04, "Chittagong Division"},                          // ChittagongDivision
        {0x05, "Khulna Division"},                              // KhulnaDivision
        {0x06, "Mymensingh Division"},                          // MymensinghDivision
        {0x07, "Rajshahi Division"},                            // RajshahiDivision
        {0x08, "Rangpur Division"},                             // RangpurDivision
        {0x09, "Sylhet Division"},                              // SylhetDivision
        {0x01, "Bhutan"},                                       // Default
        {0x02, "Thimphu District"},                             // ThimphuDistrict
        {0x03, "Bumthang District"},                            // BumthangDistrict
        {0x04, "Chukha District"},                              // ChukhaDistrict
        {0x05, "Dagana District"},                              // DaganaDistrict
        {0x06, "Gasa District"},                                // GasaDistrict
        {0x07, "Haa District"},                                 // HaaDistrict
        {0x08, "Lhuntse District"},                             // LhuntseDistrict
        {0x09, "Mongar"},                                       // Mongar
        {0x0A, "Paro"},                                         // Paro
        {0x0B, "Pemagatshel District"},                         // PemagatshelDistrict
        {0x0C, "Punakha District"},                             // PunakhaDistrict
        {0x0D, "Samdrup Jongkhar District"},                    // SamdrupJongkharDistrict
        {0x0E, "Samtse District"},                              // SamtseDistrict
        {0x0F, "Sarpang District"},                             // SarpangDistrict
        {0x10, "Trashigang District"},                          // TrashigangDistrict
        {0x11, "Trashiyangtse District"},                       // TrashiyangtseDistrict
        {0x12, "Trongsa District"},                             // TrongsaDistrict
        {0x13, "Tsirang District"},                             // TsirangDistrict
        {0x14, "Wangdue Phodrang District"},                    // WangduePhodrangDistrict
        {0x15, "Zhemgang District"},                            // ZhemgangDistrict
        {0x01, "Brunei"},                                       // Default
        {0x02, "Brunei-Muara District"},                        // BruneiMuaraDistrict
        {0x03, "Belait District"},                              // BelaitDistrict
        {0x04, "Temburong District"},                           // TemburongDistrict
        {0x05, "Tutong District"},                              // TutongDistrict
        {0x01, "Maldives"},                                     // Default
        {0x02, "North Central"},                                // NorthCentral
        {0x03, "Central"},                                      // Central
        {0x04, "North"},                                        // North
        {0x05, "South Central"},                                // SouthCentral
        {0x06, "South"},                                        // South
        {0x07, "Upper North"},                                  // UpperNorth
        {0x08, "Upper South"},                                  // UpperSouth
        {0x01, "Sri Lanka"},                                    // Default
        {0x02, "Western Province"},                             // WesternProvince
        {0x03, "Central Province"},                             // CentralProvince
        {0x04, "Eastern Province"},                             // EasternProvince
        {0x05, "North Central Province"},                       // NorthCentralProvince
        {0x06, "Northern Province"},                            // NorthernProvince
        {0x07, "North Western Province"},                       // NorthWesternProvince
        {0x08, "Sabaragamuwa Province"},                        // SabaragamuwaProvince
        {0x09, "Southern Province"},                            // SouthernProvince
        {0x0A, "Uva Province"},                                 // UvaProvince
        {0x01, "Timor-Leste"},                                  // Default
        {0x02, "Dili Municipality"},                            // DiliMunicipality
        {0x03, "Aileu Municipality"},                           // AileuMunicipality
        {0x04, "Ainaro Municipality"},                          // AinaroMunicipality
        {0x05, "Baucau Municipality"},                          // BaucauMunicipality
        {0x06, "Bobonaro Municipality"},                        // BobonaroMunicipality
        {0x07, "Cova Lima Municipality"},                       // CovaLimaMunicipality
        {0x08, "Ermera Municipality"},                          // ErmeraMunicipality
        {0x09, "Lautém Municipality"},                          // LautemMunicipality
        {0x0A, "Liquiçá Municipality"},                         // LiquicaMunicipality
        {0x0B, "Manatuto Municipality"},                        // ManatutoMunicipality
        {0x0C, "Manufahi Municipality"},                        // ManufahiMunicipality
        {0x0D, "Oecusse"},                                      // Oecusse
        {0x0E, "Viqueque Municipality"},                        // ViquequeMunicipality
        {0x01, "British Indian Ocean Territory"},               // BritishIndianOceanTerritory
        {0x01, "Hong Kong"},                                    // Default
        {0x02, "New Territories"},                              // NewTerritories
        {0x03, "Hong Kong Island"},                             // HongKongIsland
        {0x04, "Kowloon"},                                      // Kowloon
        {0x01, "Macao"},                                        // Macao
        {0x01, "Cook Islands"},                                 // Default
        {0x02, "Southern"},                                     // Southern
        {0x03, "Northern"},                                     // Northern
        {0x01, "Niue"},                                         // Niue
        {0x01, "Norfolk Island"},                               // NorfolkIsland
        {0x01, "Northern Mariana Islands"},                     // Default
        {0x02, "Saipan"},                                       // Saipan
        {0x03, "Northern Islands Municipality"},                // NorthernIslandsMunicipality
        {0x04, "Tinian"},                                       // Tinian
        {0x05, "Rota"},                                         // Rota
        {0x01, "American Samoa"},                               // Default
        {0x02, "Eastern District"},                             // EasternDistrict
        {0x03, "Manu'a District"},                              // ManuADistrict
        {0x04, "Rose Atoll"},                                   // RoseAtoll
        {0x05, "Swains Island"},                                // SwainsIsland
        {0x06, "Western District"},                             // WesternDistrict
        {0x01, "Guam"},                                         // Guam
        {0x01, "Indonesia"},                                    // Default
        {0x02, "Jakarta Raya"},                                 // JakartaRaya
        {0x03, "Aceh"},                                         // Aceh
        {0x04, "Bali"},                                         // Bali
        {0x05, "Bengkulu"},                                     // Bengkulu
        {0x06, "Jambi"},                                        // Jambi
        {0x07, "Central Java"},                                 // CentralJava
        {0x08, "East Java"},                                    // EastJava
        {0x09, "Papua"},                                        // Papua
        {0x0A, "Yogyakarta"},                                   // Yogyakarta
        {0x0B, "West Kalimantan"},                              // WestKalimantan
        {0x0C, "South Kalimantan"},                             // SouthKalimantan
        {0x0D, "Kalimantan Tengah"},                            // KalimantanTengah
        {0x0E, "Kalimantan Timur"},                             // KalimantanTimur
        {0x0F, "Lampung"},                                      // Lampung
        {0x10, "Nusa Tenggara Barat"},                          // NusaTenggaraBarat
        {0x11, "East Nusa Tenggara"},                           // EastNusaTenggara
        {0x12, "Riau"},                                         // Riau
        {0x13, "Sulawesi Selatan"},                             // SulawesiSelatan
        {0x14, "Sulawesi Tengah"},                              // SulawesiTengah
        {0x15, "Sulawesi Tenggara"},                            // SulawesiTenggara
        {0x16, "West Sumatra"},                                 // WestSumatra
        {0x17, "North Sumatra"},                                // NorthSumatra
        {0x18, "Maluku"},                                       // Maluku
        {0x19, "Maluku Utara"},                                 // MalukuUtara
        {0x1A, "Jawa Barat"},                                   // JawaBarat
        {0x1B, "Sulawesi Utara"},                               // SulawesiUtara
        {0x1C, "Sumatera Selatan"},                             // SumateraSelatan
        {0x1D, "Banten"},                                       // Banten
        {0x1E, "Gorontalo"},                                    // Gorontalo
        {0x1F, "Kepulauan Bangka Belitung"},                    // KepulauanBangkaBelitung
        {0x20, "Irian Jaya Barat"},                             // IrianJayaBarat
        {0x21, "Kepulauan Riau"},                               // KepulauanRiau
        {0x22, "Sulawesi Barat"},                               // SulawesiBarat
        {0x01, "Singapore"},                                    // Singapore
        {0x01, "Thailand"},                                     // Default
        {0x02, "Krung Thep Mahanakhon"},                        // KrungThepMahanakhon
        {0x03, "Mae Hong Son"},                                 // MaeHongSon
        {0x04, "Chiang Mai"},                                   // ChiangMai
        {0x05, "Chiang Rai"},                                   // ChiangRai
        {0x06, "Nan"},                                          // Nan
        {0x07, "Lamphun"},                                      // Lamphun
        {0x08, "Lampang"},                                      // Lampang
        {0x09, "Phrae"},                                        // Phrae
        {0x0A, "Tak"},                                          // Tak
        {0x0B, "Sukhothai"},                                    // Sukhothai
        {0x0C, "Uttaradit"},                                    // Uttaradit
        {0x0D, "Kamphaeng Phet"},                               // KamphaengPhet
        {0x0E, "Phitsanulok"},                                  // Phitsanulok
        {0x0F, "Phichit"},                                      // Phichit
        {0x10, "Phetchabun"},                                   // Phetchabun
        {0x11, "Uthai Thani"},                                  // UthaiThani
        {0x12, "Nakhon Sawan"},                                 // NakhonSawan
        {0x13, "Nong Khai"},                                    // NongKhai
        {0x14, "Loei"},                                         // Loei
        {0x15, "Sakon Nakhon"},                                 // SakonNakhon
        {0x16, "Khon Kaen"},                                    // KhonKaen
        {0x17, "Kalasin"},                                      // Kalasin
        {0x18, "Maha Sarakham"},                                // MahaSarakham
        {0x19, "Roi Et"},                                       // RoiEt
        {0x1A, "Chaiyaphum"},                                   // Chaiyaphum
        {0x1B, "Nakhon Ratchasima"},                            // NakhonRatchasima
        {0x1C, "Buriram"},                                      // Buriram
        {0x1D, "Surin"},                                        // Surin
        {0x1E, "Sisaket"},                                      // Sisaket
        {0x1F, "Narathiwat"},                                   // Narathiwat
        {0x20, "Chai Nat"},                                     // ChaiNat
        {0x21, "Sing Buri"},                                    // SingBuri
        {0x22, "Lop Buri"},                                     // LopBuri
        {0x23, "Ang Thong"},                                    // AngThong
        {0x24, "Phra Nakhon Si Ayutthaya"},                     // PhraNakhonSiAyutthaya
        {0x25, "Sara Buri"},                                    // SaraBuri
        {0x26, "Nonthaburi"},                                   // Nonthaburi
        {0x27, "Pathum Thani"},                                 // PathumThani
        {0x28, "Phayao"},                                       // Phayao
        {0x29, "Samut Prakan"},                                 // SamutPrakan
        {0x2A, "Nakhon Nayok"},                                 // NakhonNayok
        {0x2B, "Chachoengsao"},                                 // Chachoengsao
        {0x2C, "Chon Buri"},                                    // ChonBuri
        {0x2D, "Rayong"},                                       // Rayong
        {0x2E, "Chanthaburi"},                                  // Chanthaburi
        {0x2F, "Trat"},                                         // Trat
        {0x30, "Kanchanaburi"},                                 // Kanchanaburi
        {0x31, "Suphan Buri"},                                  // SuphanBuri
        {0x32, "Ratchaburi"},                                   // Ratchaburi
        {0x33, "Nakhon Pathom"},                                // NakhonPathom
        {0x34, "Samut Songkhram"},                              // SamutSongkhram
        {0x35, "Samut Sakhon"},                                 // SamutSakhon
        {0x36, "Phetchaburi"},                                  // Phetchaburi
        {0x37, "Prachuap Khiri Khan"},                          // PrachuapKhiriKhan
        {0x38, "Chumphon"},                                     // Chumphon
        {0x39, "Ranong"},                                       // Ranong
        {0x3A, "Surat Thani"},                                  // SuratThani
        {0x3B, "Phangnga"},                                     // Phangnga
        {0x3C, "Phuket"},                                       // Phuket
        {0x3D, "Krabi"},                                        // Krabi
        {0x3E, "Nakhon Si Thammarat"},                          // NakhonSiThammarat
        {0x3F, "Trang"},                                        // Trang
        {0x40, "Phatthalung"},                                  // Phatthalung
        {0x41, "Satun"},                                        // Satun
        {0x42, "Songkhla"},                                     // Songkhla
        {0x43, "Pattani"},                                      // Pattani
        {0x44, "Yala"},                                         // Yala
        {0x45, "Yasothon"},                                     // Yasothon
        {0x46, "Nakhon Phanom"},                                // NakhonPhanom
        {0x47, "Prachin Buri"},                                 // PrachinBuri
        {0x48, "Ubon Ratchathani"},                             // UbonRatchathani
        {0x49, "Udon Thani"},                                   // UdonThani
        {0x4A, "Amnat Charoen"},                                // AmnatCharoen
        {0x4B, "Mukdahan"},                                     // Mukdahan
        {0x4C, "Nong Bua Lamphu"},                              // NongBuaLamphu
        {0x4D, "Sa Kaeo"},                                      // SaKaeo
        {0x01, "Philippines"},                                  // Default
        {0x02, "Manila"},                                       // Manila
        {0x03, "Autonomous Region in Muslim Mindanao"},         // AutonomousRegionInMuslimMindanao
        {0x04, "Bicol"},                                        // Bicol
        {0x05, "Cagayan"},                                      // Cagayan
        {0x06, "Calabarzon"},                                   // Calabarzon
        {0x07, "Caraga"},                                       // Caraga
        {0x08, "Central Luzon"},                                // CentralLuzon
        {0x09, "Central Visayas"},                              // CentralVisayas
        {0x0A, "Cordillera"},                                   // Cordillera
        {0x0B, "Davao"},                                        // Davao
        {0x0C, "Eastern Visayas"},                              // EasternVisayas
        {0x0D, "Ilocos"},                                       // Ilocos
        {0x0E, "Mimaro"},                                       // Mimaro
        {0x0F, "Mindanao"},                                     // Mindanao
        {0x10, "Northern Mindanao"},                            // NorthernMindanao
        {0x11, "Soccsksargen"},                                 // Soccsksargen
        {0x12, "Western Visayas"},                              // WesternVisayas
        {0x13, "Zamboanga Peninsula"},                          // ZamboangaPeninsula
        {0x01, "Malaysia"},                                     // Default
        {0x02, "Kuala Lumpur"},                                 // KualaLumpur
        {0x03, "Johor"},                                        // Johor
        {0x04, "Kedah"},                                        // Kedah
        {0x05, "Kelantan"},                                     // Kelantan
        {0x06, "Melaka"},                                       // Melaka
        {0x07, "Negeri Sembilan"},                              // NegeriSembilan
        {0x08, "Pahang"},                                       // Pahang
        {0x09, "Perak"},                                        // Perak
        {0x0A, "Perlis"},                                       // Perlis
        {0x0B, "Penang"},                                       // Penang
        {0x0C, "Sarawak"},                                      // Sarawak
        {0x0D, "Selangor"},                                     // Selangor
        {0x0E, "Terengganu"},                                   // Terengganu
        {0x0F, "Labuan"},                                       // Labuan
        {0x10, "Sabah"},                                        // Sabah
        {0x11, "Putrajaya"},                                    // Putrajaya
        {0x01, "Saint Barthélemy"},                             // Default
        {0x02, "Sous le Vent Parish"},                          // SousLeVentParish
        {0x03, "Au Vent Parish"},                               // AuVentParish
        {0x01, "Saint Martin"},                                 // SaintMartin
        {0x01, "Saint Pierre and Miquelon"},                    // Default
        {0x02, "Saint Pierre"},                                 // SaintPierre
        {0x03, "Miquelon"},                                     // Miquelon
        {0x01, "China"},                                        // Default
        {0x02, "Beijing"},                                      // Beijing
        {0x03, "Chongqing"},                                    // Chongqing
        {0x04, "Shanghai"},                                     // Shanghai
        {0x05, "Tianjin"},                                      // Tianjin
        {0x06, "Anhui"},                                        // Anhui
        {0x07, "Fujian"},                                       // Fujian
        {0x08, "Gansu"},                                        // Gansu
        {0x09, "Guangdong"},                                    // Guangdong
        {0x0A, "Guizhou"},                                      // Guizhou
        {0x0B, "Hainan"},                                       // Hainan
        {0x0C, "Hebei"},                                        // Hebei
        {0x0D, "Heilongjiang"},                                 // Heilongjiang
        {0x0E, "Henan"},                                        // Henan
        {0x0F, "Hubei"},                                        // Hubei
        {0x10, "Húnán"},                                        // HunanVanilla
        {0x10, "Hunan"},                                        // Hunan
        {0x11, "Jiangsu"},                                      // Jiangsu
        {0x12, "Jiangxi"},                                      // Jiangxi
        {0x13, "Jilin"},                                        // Jilin
        {0x14, "Liaoning"},                                     // Liaoning
        {0x15, "Qinghai"},                                      // Qinghai
        {0x16, "Shaanxi"},                                      // Shannxi
        {0x17, "Shandong"},                                     // Shandong
        {0x18, "Shanxi"},                                       // Shanxi
        {0x19, "Sichuan"},                                      // Sichuan
        {0x1A, "Yunnan"},                                       // Yunnan
        {0x1B, "Zhejiang"},                                     // Zhejiang
        {0x1C, "Taiwan"},                                       // Taiwan
        {0x1D, "Guangxi-Zhuangzu"},                             // GuangxiZhuangzu
        {0x1D, "Guangxi"},                                      // Guangxi
        {0x1E, "Nei-Menggu"},                                   // NeiMenggu
        {0x1E, "Inner Mongolia"},                               // InnerMongolia
        {0x1F, "Ningxia-huizu"},                                // NingxiaHuizu
        {0x1F, "Ningxia"},                                      // Ningxia
        {0x20, "Xinjiang-Weiwu'er-zu"},                         // XinjiangWeiwuErZu
        {0x20, "Xinjiang"},                                     // Xinjiang
        {0x21, "Xizang"},                                       // Xizang
        {0x21, "Tibet"},                                        // Tibet
        {0x01, "Afghanistan"},                                  // Default
        {0x02, "Kabul"},                                        // Kabul
        {0x03, "Badakhshan"},                                   // Badakhshan
        {0x04, "Badghis"},                                      // Badghis
        {0x05, "Baghlan"},                                      // Baghlan
        {0x06, "Balkh"},                                        // Balkh
        {0x07, "Bamyan"},                                       // Bamyan
        {0x08, "Daykundi"},                                     // Daykundi
        {0x09, "Farah"},                                        // Farah
        {0x0A, "Faryab"},                                       // Faryab
        {0x0B, "Ghazni"},                                       // Ghazni
        {0x0C, "Ghor"},                                         // Ghor
        {0x0D, "Helmand"},                                      // Helmand
        {0x0E, "Herat"},                                        // Herat
        {0x0F, "Jowzjan"},                                      // Jowzjan
        {0x10, "Kandahar"},                                     // Kandahar
        {0x11, "Kapisa"},                                       // Kapisa
        {0x12, "Khost"},                                        // Khost
        {0x13, "Kunar"},                                        // Kunar
        {0x14, "Kunduz"},                                       // Kunduz
        {0x15, "Laghman"},                                      // Laghman
        {0x16, "Logar"},                                        // Logar
        {0x17, "Nangarhar"},                                    // Nangarhar
        {0x18, "Nimruz"},                                       // Nimruz
        {0x19, "Nuristan"},                                     // Nuristan
        {0x1A, "Paktia"},                                       // Paktia
        {0x1B, "Paktika"},                                      // Paktika
        {0x1C, "Panjshir"},                                     // Panjshir
        {0x1D, "Parwan"},                                       // Parwan
        {0x1E, "Samangan"},                                     // Samangan
        {0x1F, "Sar-e Pol"},                                    // SarEPol
        {0x20, "Takhar"},                                       // Takhar
        {0x21, "Urozgan"},                                      // Urozgan
        {0x22, "Wardak"},                                       // Wardak
        {0x23, "Zabul"},                                        // Zabul
        {0x01, "Kazakhstan"},                                   // Default
        {0x02, "Nur-Sultan"},                                   // NurSultan
        {0x03, "Akmola Region"},                                // AkmolaRegion
        {0x04, "Aktobe Region"},                                // AktobeRegion
        {0x05, "Almaty"},                                       // Almaty
        {0x06, "Almaty Region"},                                // AlmatyRegion
        {0x07, "Atyrau Region"},                                // AtyrauRegion
        {0x08, "Baikonur"},                                     // Baikonur
        {0x09, "East Kazakhstan Region"},                       // EastKazakhstanRegion
        {0x0A, "Jambyl Region"},                                // JambylRegion
        {0x0B, "Karaganda Region"},                             // KaragandaRegion
        {0x0C, "Kostanay Region"},                              // KostanayRegion
        {0x0D, "Kyzylorda Region"},                             // KyzylordaRegion
        {0x0E, "Magystau Region"},                              // MagystauRegion
        {0x0F, "North Kazakhstan Region"},                      // NorthKazakhstanRegion
        {0x10, "Pavlodar Region"},                              // PavlodarRegion
        {0x11, "Shymkent"},                                     // Shymkent
        {0x12, "Turkistan Region"},                             // TurkistanRegion
        {0x13, "West Kazakhstan Region"},                       // WestKazakhstanRegion
        {0x01, "Kyrgyzstan"},                                   // Default
        {0x02, "Chuy Region"},                                  // ChuyRegion
        {0x03, "Batken Region"},                                // BatkenRegion
        {0x04, "Issyk-Kul Region"},                             // IssykKulRegion
        {0x05, "Jalal-Abad Region"},                            // JalalAbadRegion
        {0x06, "Naryn Region"},                                 // NarynRegion
        {0x07, "Osh Region"},                                   // OshRegion
        {0x08, "Talas Region"},                                 // TalasRegion
        {0x01, "Pakistan"},                                     // Default
        {0x02, "Islamabad Capital Territory"},                  // IslamabadCapitalTerritory
        {0x03, "Azad Jammu and Kashmir"},                       // AzadJammuAndKashmir
        {0x04, "Balochistan"},                                  // Balochistan
        {0x05, "Gilgit-Baltistan"},                             // GilgitBaltistan
        {0x06, "Khyber Pakhtunkhwa"},                           // KhyberPakhtunkhwa
        {0x07, "Punjab"},                                       // Punjab
        {0x08, "Sindh"},                                        // Sindh
        {0x01, "Tajikistan"},                                   // Default
        {0x02, "Districts of Republican Subordination"}, // DistrictsOfRepublicanSubordination
        {0x03, "Gorno-Badakhshan Autonomous Region"},    // GornoBadakhshanAutonomousRegion
        {0x04, "Khatlon Region"},                        // KhatlonRegion
        {0x05, "Sughd Region"},                          // SughdRegion
        {0x01, "Turkmenistan"},                          // Default
        {0x02, "Ashgabat"},                              // Ashgabat
        {0x03, "Ahal Region"},                           // AhalRegion
        {0x04, "Balkan Region"},                         // BalkanRegion
        {0x05, "Dashoguz Region"},                       // DashoguzRegion
        {0x06, "Lebap Region"},                          // LebapRegion
        {0x07, "Mary Region"},                           // MaryRegion
        {0x01, "Uzbekistan"},                            // Default
        {0x02, "Tashkent Region"},                       // TashkentRegion
        {0x03, "Andijan Region"},                        // AndijanRegion
        {0x04, "Bukhara Region"},                        // BukharaRegion
        {0x05, "Fergana Region"},                        // FerganaRegion
        {0x06, "Jizzakh Region"},                        // JizzakhRegion
        {0x07, "Karakalpakstan"},                        // Karakalpakstan
        {0x08, "Namangan Region"},                       // NamanganRegion
        {0x09, "Navoiy Region"},                         // NavoiyRegion
        {0x0A, "Qashqadaryo Region"},                    // QashqadaryoRegion
        {0x0B, "Samarqand Region"},                      // SamarqandRegion
        {0x0C, "Sirdaryo Region"},                       // SirdaryoRegion
        {0x0D, "Surxondaryo Region"},                    // SurxondaryoRegion
        {0x0E, "Xorazm Region"},                         // XorazmRegion
        {0x01, "U.A.E"},                                 // Default
        {0x02, "Abu Dhabi"},                             // AbuDhabi
        {0x03, "‘Ajman"},                                // Ajman
        {0x04, "Ash Shariqah"},                          // AshShariqah
        {0x05, "Ras al-Khaimah"},                        // RasAlKhaimah
        {0x06, "Dubai"},                                 // Dubai
        {0x07, "Al Fujayrah"},                           // AlFujayrah
        {0x08, "Umm al Qaywayn"},                        // UmmAlQaywayn
        {0x01, "India"},                                 // Default
        {0x02, "Delhi"},                                 // Delhi
        {0x03, "Andaman and Nicobar Islands"},           // AndamanAndNicobarIslands
        {0x04, "Andhra Pradesh"},                        // AndhraPradesh
        {0x05, "Assam"},                                 // Assam
        {0x06, "Chandigarh"},                            // Chandigarh
        {0x07, "Dadra and Nagar Haveli"},                // DadraAndNagarHaveli
        {0x08, "Gujarat"},                               // Gujarat
        {0x09, "Haryana"},                               // Haryana
        {0x0A, "Himachal Pradesh"},                      // HimachalPradesh
        {0x0C, "Kerala"},                                // Kerala
        {0x0D, "Lakshadweep"},                           // Lakshadweep
        {0x0E, "Maharashtra"},                           // Maharashtra
        {0x0F, "Manipur"},                               // Manipur
        {0x10, "Meghalaya"},                             // Meghalaya
        {0x11, "Karnataka"},                             // Karnataka
        {0x12, "Nagaland"},                              // Nagaland
        {0x13, "Odisha"},                                // Odisha
        {0x14, "Puducherry"},                            // Puducherry
        {0x15, "Punjab"},                                // Punjab
        {0x16, "Rajasthan"},                             // Rajasthan
        {0x17, "Tamil Nadu"},                            // TamilNadu
        {0x18, "Tripura"},                               // Tripura
        {0x19, "West Bengal"},                           // WestBengal
        {0x1A, "Sikkim"},                                // Sikkim
        {0x1C, "Mizoram"},                               // Mizoram
        {0x1D, "Daman and Diu"},                         // DamanAndDiu
        {0x1E, "Goa"},                                   // Goa
        {0x1F, "Bihar"},                                 // Bihar
        {0x20, "Madhya Pradesh"},                        // MadhyaPradesh
        {0x21, "Uttar Pradesh"},                         // UttarPradesh
        {0x22, "Chhattisgarh"},                          // Chhattisgarh
        {0x23, "Jharkhand"},                             // Jharkhand
        {0x24, "Uttarakhand"},                           // Uttarakhand
        {0x25, "Other"},                                 // Other
        {0x01, "Egypt"},                                 // Default
        {0x02, "Al Qahirah"},                            // AlQahirah
        {0x03, "Ad Daqahliyah"},                         // AdDaqahliyah
        {0x04, "Al Bahr al Ahmar"},                      // AlBahrAlAhmar
        {0x05, "Al Buhayrah"},                           // AlBuhayrah
        {0x06, "Al Fayyum"},                             // AlFayyum
        {0x07, "Al Gharbiyah"},                          // AlGharbiyah
        {0x08, "Al Iskandariyah"},                       // AlIskandariyah
        {0x09, "Al Isma‘iliyah"},                        // AlIsmaIliyah
        {0x0A, "Al Jizah"},                              // AlJizah
        {0x0B, "Al Minufiyah"},                          // AlMinufiyah
        {0x0C, "Al Minya"},                              // AlMinya
        {0x0D, "Al Qalyubiyah"},                         // AlQalyubiyah
        {0x0E, "Al Wadi al Jadid"},                      // AlWadiAlJadid
        {0x0F, "Ash Sharqiyah"},                         // AshSharqiyah
        {0x10, "As Suways"},                             // AsSuways
        {0x11, "Aswan"},                                 // Aswan
        {0x12, "Asyut"},                                 // Asyut
        {0x13, "Bani Suwayf"},                           // BaniSuwayf
        {0x14, "Bur Sa‘id"},                             // BurSaId
        {0x15, "Dumyat"},                                // Dumyat
        {0x16, "Kafr ash Shaykh"},                       // KafrAshShaykh
        {0x17, "Matruh"},                                // Matruh
        {0x18, "Qina"},                                  // Qina
        {0x19, "Suhaj"},                                 // Suhaj
        {0x1A, "Janub Sina'"},                           // JanubSina
        {0x1B, "Shamal Sina'"},                          // ShamalSina
        {0x1C, "Luxor"},                                 // Luxor
        {0x01, "Oman"},                                  // Default
        {0x02, "Masqat"},                                // Masqat
        {0x03, "Ad Dakhiliyah"},                         // AdDakhiliyah
        {0x04, "Al Batinah"},                            // AlBatinah
        {0x05, "Al Wusta"},                              // AlWusta
        {0x06, "Ash Sharqiyah"},                         // AshSharqiyah
        {0x07, "Az Zahirah"},                            // AzZahirah
        {0x08, "Musandam"},                              // Musandam
        {0x09, "Zufar"},                                 // Zufar
        {0x01, "Qatar"},                                 // Default
        {0x02, "Ad-Dawhah"},                             // AdDawhah
        {0x03, "Al Daayen"},                             // AlDaayen
        {0x04, "Al Khor"},                               // AlKhor
        {0x05, "Al Rayyan"},                             // AlRayyan
        {0x06, "Al Shamal"},                             // AlShamal
        {0x07, "Al Wakrah"},                             // AlWakrah
        {0x08, "Al Shahaniya"},                          // AlShahaniya
        {0x09, "Umm Salal"},                             // UmmSalal
        {0x01, "Kuwait"},                                // Default
        {0x02, "Al Asimah Governorate"},                 // AlAsimahGovernorate
        {0x03, "Ahmadi Governorate"},                    // AhmadiGovernorate
        {0x04, "Farwaniya Governorate"},                 // FarwaniyaGovernorate
        {0x05, "Hawalli Governorate"},                   // HawalliGovernorate
        {0x06, "Jahra Governorate"},                     // JahraGovernorate
        {0x07, "Mubarak Al-Kabeer Governorate"},         // MubarakAlKabeerGovernorate
        {0x01, "Saudi Arabia"},                          // Default
        {0x02, "Ar Riyad"},                              // ArRiyad
        {0x03, "Al Bahah"},                              // AlBahah
        {0x04, "Al Madinah"},                            // AlMadinah
        {0x05, "Ash Sharqiyah"},                         // AshSharqiyah
        {0x06, "Al Qasim"},                              // AlQasim
        {0x07, "Asir"},                                  // Asir
        {0x08, "Ha'il"},                                 // HaIl
        {0x09, "Makkah"},                                // Makkah
        {0x0A, "Al Hudud ash Shamaliyah"},               // AlHududAshShamaliyah
        {0x0B, "Najran"},                                // Najran
        {0x0C, "Jizan"},                                 // Jizan
        {0x0D, "Tabuk"},                                 // Tabuk
        {0x0E, "Al Jawf"},                               // AlJawf
        {0x01, "Syria"},                                 // Default
        {0x02, "Damascus"},                              // Damascus
        {0x03, "Al Hasakah"},                            // AlHasakah
        {0x04, "Al Ladhiqiyah"},                         // AlLadhiqiyah
        {0x05, "Al Qunaytirah"},                         // AlQunaytirah
        {0x06, "Ar Raqqah"},                             // ArRaqqah
        {0x07, "As Suwayda'"},                           // AsSuwayda
        {0x08, "Dar‘a"},                                 // DarA
        {0x09, "Dayr az Zawr"},                          // DayrAzZawr
        {0x0A, "Rif Dimashq"},                           // RifDimashq
        {0x0B, "Halab"},                                 // Halab
        {0x0C, "Hamah"},                                 // Hamah
        {0x0D, "Hims"},                                  // Hims
        {0x0E, "Idlib"},                                 // Idlib
        {0x0F, "Tartus"},                                // Tartus
        {0x01, "Bahrain"},                               // Default
        {0x02, "Capital Governorate"},                   // CapitalGovernorate
        {0x03, "Muharraq Governorate"},                  // MuharraqGovernorate
        {0x04, "Northern Governorate"},                  // NorthernGovernorate
        {0x05, "Southern Governorate"},                  // SouthernGovernorate
        {0x01, "Jordan"},                                // Default
        {0x02, "Amman Governorate"},                     // AmmanGovernorate
        {0x03, "Ajloun Governorate"},                    // AjlounGovernorate
        {0x04, "Aqaba Governorate"},                     // AqabaGovernorate
        {0x05, "Balqa Governorate"},                     // BalqaGovernorate
        {0x06, "Irbid Governorate"},                     // IrbidGovernorate
        {0x07, "Jerash Governorate"},                    // JerashGovernorate
        {0x08, "Karak Governorate"},                     // KarakGovernorate
        {0x09, "Ma'an Governorate"},                     // MaAnGovernorate
        {0x0A, "Madaba Governorate"},                    // MadabaGovernorate
        {0x0B, "Mafraq Governorate"},                    // MafraqGovernorate
        {0x0C, "Tafilah Governorate"},                   // TafilahGovernorate
        {0x0D, "Zarqa Governorate"},                     // ZarqaGovernorate
        {0x01, "Iran"},                                  // Default
        {0x02, "Region 1"},                              // Region1
        {0x03, "Region 2"},                              // Region2
        {0x04, "Region 3"},                              // Region3
        {0x05, "Region 4"},                              // Region4
        {0x06, "Region 5"},                              // Region5
        {0x01, "Iraq"},                                  // Default
        {0x02, "Baghdad Governorate"},                   // BaghdadGovernorate
        {0x03, "Al Anbar Governorate"},                  // AlAnbarGovernorate
        {0x04, "Al-Qādisiyyah Governorate"},             // AlQadisiyyahGovernorate
        {0x05, "Babil Governorate"},                     // BabilGovernorate
        {0x06, "Basra Governorate"},                     // BasraGovernorate
        {0x07, "Dhi Qar Governorate"},                   // DhiQarGovernorate
        {0x08, "Diyala Governorate"},                    // DiyalaGovernorate
        {0x09, "Dohuk Governorate"},                     // DohukGovernorate
        {0x0A, "Erbil Governorate"},                     // ErbilGovernorate
        {0x0B, "Halabja Governorate"},                   // HalabjaGovernorate
        {0x0C, "Karbala Governorate"},                   // KarbalaGovernorate
        {0x0D, "Kirkuk Governorate"},                    // KirkukGovernorate
        {0x0E, "Maysan Governorate"},                    // MaysanGovernorate
        {0x0F, "Muthanna Governorate"},                  // MuthannaGovernorate
        {0x10, "Najaf Governorate"},                     // NajafGovernorate
        {0x11, "Nineveh Governorate"},                   // NinevehGovernorate
        {0x12, "Saladin Governorate"},                   // SaladinGovernorate
        {0x13, "Sulaymaniyah Governorate"},              // SulaymaniyahGovernorate
        {0x14, "Wasit Governorate"},                     // WasitGovernorate
        {0x01, "Israel"},                                // Default
        {0x02, "Jerusalem District"},                    // JerusalemDistrict
        {0x03, "Central District"},                      // CentralDistrict
        {0x04, "Haifa District"},                        // HaifaDistrict
        {0x05, "Judea and Samaria Area"},                // JudeaAndSamariaArea
        {0x06, "Northern District"},                     // NorthernDistrict
        {0x07, "Southern District"},                     // SouthernDistrict
        {0x08, "Tel Aviv District"},                     // TelAvivDistrict
        {0x01, "Lebanon"},                               // Default
        {0x02, "Beirut Governorate"},                    // BeirutGovernorate
        {0x03, "Akkar Governorate"},                     // AkkarGovernorate
        {0x04, "Baalbek-Hermel Governorate"},            // BaalbekHermelGovernorate
        {0x05, "Beqaa Governorate"},                     // BeqaaGovernorate
        {0x06, "Mount Lebanon Governorate"},             // MountLebanonGovernorate
        {0x07, "Nabatieh Governorate"},                  // NabatiehGovernorate
        {0x08, "North Governorate"},                     // NorthGovernorate
        {0x09, "South Governorate"},                     // SouthGovernorate
        {0x01, "State of Palestine"},                    // Default
        {0x02, "West Bank"},                             // WestBank
        {0x02, "Ramallah and al-Bireh"},                 // RamallahAndAlBireh
        {0x03, "Gaza Strip"},                            // GazaStrip
        {0x03, "Gaza"},                                  // Gaza
        {0x04, "Jerusalem"},                             // Jerusalem
        {0x05, "Bethlehem"},                             // Bethlehem
        {0x06, "Deir al-Balah"},                         // DeirAlBalah
        {0x07, "Hebron"},                                // Hebron
        {0x08, "Jenin"},                                 // Jenin
        {0x09, "Jericho"},                               // Jericho
        {0x0A, "Khan Yunis"},                            // KhanYunis
        {0x0B, "Nablus"},                                // Nablus
        {0x0C, "North Gaza"},                            // NorthGaza
        {0x0D, "Qalqilya"},                              // Qalqilya
        {0x0E, "Rafah"},                                 // Rafah
        {0x0F, "Salfit"},                                // Salfit
        {0x10, "Tubas"},                                 // Tubas
        {0x11, "Tulkarm"},                               // Tulkarm
        {0x01, "Yemen"},                                 // Default
        {0x02, "Sanaa Governorate"},                     // SanaaGovernorate
        {0x03, "'Amran Governorate"},                    // AmranGovernorate
        {0x04, "Abyan Governorate"},                     // AbyanGovernorate
        {0x05, "Aden Governorate"},                      // AdenGovernorate
        {0x06, "Al Bayda Governorate"},                  // AlBaydaGovernorate
        {0x07, "Al Hudaydah Governorate"},               // AlHudaydahGovernorate
        {0x08, "Al Jawf Governorate"},                   // AlJawfGovernorate
        {0x09, "Al Mahrah Governorate"},                 // AlMahrahGovernorate
        {0x0A, "Al Mahwit Governorate"},                 // AlMahwitGovernorate
        {0x0B, "Dhale Governorate"},                     // DhaleGovernorate
        {0x0C, "Dhamar Governorate"},                    // DhamarGovernorate
        {0x0D, "Hadhramaut Governorate"},                // HadhramautGovernorate
        {0x0E, "Hajjah Governorate"},                    // HajjahGovernorate
        {0x0F, "Ibb Governorate"},                       // IbbGovernorate
        {0x10, "Lahij Governorate"},                     // LahijGovernorate
        {0x11, "Ma'rib Governorate"},                    // MaRibGovernorate
        {0x12, "Raymah Governorate"},                    // RaymahGovernorate
        {0x13, "Saada Governorate"},                     // SaadaGovernorate
        {0x14, "Shabwah Governorate"},                   // ShabwahGovernorate
        {0x15, "Socotra Governorate"},                   // SocotraGovernorate
        {0x16, "Taiz Governorate"},                      // TaizGovernorate
        {0x01, "San Marino"},                            // SanMarino
        {0x01, "Vatican City"},                          // VaticanCity
        {0x01, "Bermuda"},                               // Bermuda
        {0x01, "French Polynesia"},                      // Default
        {0x02, "Windward Islands"},                      // WindwardIslands
        {0x03, "Austral Islands"},                       // AustralIslands
        {0x04, "Leeward Islands"},                       // LeewardIslands
        {0x05, "Marquesas Islands"},                     // MarquesasIslands
        {0x06, "Tuamotu-Gambier"},                       // TuamotuGambier
        {0x01, "Réunion"},                               // Reunion
        {0x01, "Mayotte"},                               // Mayotte
        {0x01, "New Caledonia"},                         // Default
        {0x02, "South Province"},                        // SouthProvince
        {0x03, "Loyalty Islands Province"},              // LoyaltyIslandsProvince
        {0x04, "North Province"},                        // NorthProvince
        {0x01, "Wallis and Futuna"},                     // Default
        {0x02, "Uvea"},                                  // Uvea
        {0x03, "Alo"},                                   // Alo
        {0x04, "Sigave"},                                // Sigave
        {0x01, "Nigeria"},                               // Default
        {0x02, "Federal Capital Territory"},             // FederalCapitalTerritory
        {0x03, "Abia"},                                  // Abia
        {0x04, "Adamawa"},                               // Adamawa
        {0x05, "Akwa Ibom"},                             // AkwaIbom
        {0x06, "Anambra"},                               // Anambra
        {0x07, "Bauchi"},                                // Bauchi
        {0x08, "Bayelsa"},                               // Bayelsa
        {0x09, "Benue"},                                 // Benue
        {0x0A, "Borno"},                                 // Borno
        {0x0B, "Cross River"},                           // CrossRiver
        {0x0C, "Delta"},                                 // Delta
        {0x0D, "Ebonyi"},                                // Ebonyi
        {0x0E, "Enugu"},                                 // Enugu
        {0x0F, "Edo"},                                   // Edo
        {0x10, "Ekiti"},                                 // Ekiti
        {0x11, "Gombe"},                                 // Gombe
        {0x12, "Imo"},                                   // Imo
        {0x13, "Jigawa"},                                // Jigawa
        {0x14, "Kaduna"},                                // Kaduna
        {0x15, "Kano"},                                  // Kano
        {0x16, "Katsina"},                               // Katsina
        {0x17, "Kebbi"},                                 // Kebbi
        {0x18, "Kogi"},                                  // Kogi
        {0x19, "Kwara"},                                 // Kwara
        {0x1A, "Lagos"},                                 // Lagos
        {0x1B, "Nasarawa"},                              // Nasarawa
        {0x1C, "Niger"},                                 // Niger
        {0x1D, "Ogun"},                                  // Ogun
        {0x1E, "Ondo"},                                  // Ondo
        {0x1F, "Osun"},                                  // Osun
        {0x20, "Oyo"},                                   // Oyo
        {0x21, "Plateau"},                               // Plateau
        {0x22, "Rivers"},                                // Rivers
        {0x23, "Sokoto"},                                // Sokoto
        {0x24, "Taraba"},                                // Taraba
        {0x25, "Yobe"},                                  // Yobe
        {0x26, "Zamfara"},                               // Zamfara
        {0x01, "Angola"},                                // Default
        {0x02, "Luanda"},                                // Luanda
        {0x03, "Bengo"},                                 // Bengo
        {0x04, "Benguela"},                              // Benguela
        {0x05, "Bié"},                                   // Bie
        {0x06, "Cabinda"},                               // Cabinda
        {0x07, "Cuando Cubango"},                        // CuandoCubango
        {0x08, "Cuanza Norte"},                          // CuanzaNorte
        {0x09, "Cuanza Sul"},                            // CuanzaSul
        {0x0A, "Cunene"},                                // Cunene
        {0x0B, "Huambo"},                                // Huambo
        {0x0C, "Huíla"},                                 // Huila
        {0x0D, "Lunda Norte"},                           // LundaNorte
        {0x0E, "Lunda Sul"},                             // LundaSul
        {0x0F, "Malanje"},                               // Malanje
        {0x10, "Moxico"},                                // Moxico
        {0x11, "Namibe"},                                // Namibe
        {0x12, "Uíge"},                                  // Uige
        {0x13, "Zaire"},                                 // Zaire
        {0x01, "Ghana"},                                 // Default
        {0x02, "Greater Accra"},                         // GreaterAccra
        {0x03, "Ashanti"},                               // Ashanti
        {0x04, "Brong Ahafo"},                           // BrongAhafo
        {0x05, "Central"},                               // Central
        {0x06, "Eastern"},                               // Eastern
        {0x07, "Northern"},                              // Northern
        {0x08, "Upper East"},                            // UpperEast
        {0x09, "Upper West"},                            // UpperWest
        {0x0A, "Volta"},                                 // Volta
        {0x0B, "Western"},                               // Western
        {0x01, "Togo"},                                  // Default
        {0x02, "Maritime"},                              // Maritime
        {0x03, "Centrale"},                              // Centrale
        {0x04, "Kara"},                                  // Kara
        {0x05, "Plateaux"},                              // Plateaux
        {0x06, "Savanes"},                               // Savanes
        {0x01, "Benin"},                                 // Default
        {0x02, "Ouémé"},                                 // Oueme
        {0x03, "Alibori"},                               // Alibori
        {0x04, "Atakora"},                               // Atakora
        {0x05, "Atlantique"},                            // Atlantique
        {0x06, "Borgou"},                                // Borgou
        {0x07, "Collines"},                              // Collines
        {0x08, "Donga"},                                 // Donga
        {0x09, "Kouffo"},                                // Kouffo
        {0x0A, "Littoral"},                              // Littoral
        {0x0B, "Mono"},                                  // Mono
        {0x0C, "Plateau"},                               // Plateau
        {0x0D, "Zou"},                                   // Zou
        {0x01, "Burkina Faso"},                          // Default
        {0x02, "Centre"},                                // Centre
        {0x03, "Boucle du Mouhoun"},                     // BoucleDuMouhoun
        {0x04, "Cascades"},                              // Cascades
        {0x05, "Centre-Est"},                            // CentreEst
        {0x06, "Centre-Nord"},                           // CentreNord
        {0x07, "Centre-Ouest"},                          // CentreOuest
        {0x08, "Centre-Sud"},                            // CentreSud
        {0x09, "Est"},                                   // Est
        {0x0A, "Hauts-Bassins"},                         // HautsBassins
        {0x0B, "Nord"},                                  // Nord
        {0x0C, "Plateau-Central"},                       // PlateauCentral
        {0x0D, "Sahel"},                                 // Sahel
        {0x0E, "Sud-Ouest"},                             // SudOuest
        {0x01, "Côte d'Ivoire"},                         // Default
        {0x02, "Yamoussoukro"},                          // Yamoussoukro
        {0x03, "Abidjan"},                               // Abidjan
        {0x04, "Bas-Sassandra"},                         // BasSassandra
        {0x05, "Comoé"},                                 // Comoe
        {0x06, "Denguélé"},                              // Denguele
        {0x07, "Gôh-Djiboua"},                           // GohDjiboua
        {0x08, "Lacs"},                                  // Lacs
        {0x09, "Lagunes"},                               // Lagunes
        {0x0A, "Montagnes"},                             // Montagnes
        {0x0B, "Sassandra-Marahoué"},                    // SassandraMarahoue
        {0x0C, "Savanes"},                               // Savanes
        {0x0D, "Vallée du Bandama"},                     // ValleeDuBandama
        {0x0E, "Woroba"},                                // Woroba
        {0x0F, "Zanzan"},                                // Zanzan
        {0x01, "Liberia"},                               // Default
        {0x02, "Montserrado"},                           // Montserrado
        {0x03, "Bomi"},                                  // Bomi
        {0x04, "Bong"},                                  // Bong
        {0x05, "Gbarpolu"},                              // Gbarpolu
        {0x06, "Grand Bassa"},                           // GrandBassa
        {0x07, "Grand Cape Mount"},                      // GrandCapeMount
        {0x08, "Grand Gedeh"},                           // GrandGedeh
        {0x09, "Grand Kru"},                             // GrandKru
        {0x0A, "Lofa"},                                  // Lofa
        {0x0B, "Margibi"},                               // Margibi
        {0x0C, "Maryland"},                              // Maryland
        {0x0D, "Nimba"},                                 // Nimba
        {0x0E, "Rivercess"},                             // Rivercess
        {0x0F, "River Gee"},                             // RiverGee
        {0x10, "Sinoe"},                                 // Sinoe
        {0x01, "Sierra Leone"},                          // Default
        {0x02, "Western Area"},                          // WesternArea
        {0x03, "Eastern Province"},                      // EasternProvince
        {0x04, "Northern Province"},                     // NorthernProvince
        {0x05, "North West Province"},                   // NorthWestProvince
        {0x06, "Southern Province"},                     // SouthernProvince
        {0x01, "Guinea"},                                // Default
        {0x02, "Conakry"},                               // Conakry
        {0x03, "Boké"},                                  // Boke
        {0x04, "Faranah"},                               // Faranah
        {0x05, "Kankan"},                                // Kankan
        {0x06, "Kindia"},                                // Kindia
        {0x07, "Labé"},                                  // Labe
        {0x08, "Mamou"},                                 // Mamou
        {0x09, "Nzérékoré"},                             // Nzerekore
        {0x01, "Guinea-Bissau"},                         // Default
        {0x02, "Bissau"},                                // Bissau
        {0x03, "East"},                                  // East
        {0x04, "North"},                                 // North
        {0x05, "South"},                                 // South
        {0x01, "Senegal"},                               // Default
        {0x02, "Dakar"},                                 // Dakar
        {0x03, "Diourbel"},                              // Diourbel
        {0x04, "Fatick"},                                // Fatick
        {0x05, "Kaffrine"},                              // Kaffrine
        {0x06, "Kaolack"},                               // Kaolack
        {0x07, "Kédougou"},                              // Kedougou
        {0x08, "Kolda"},                                 // Kolda
        {0x09, "Louga"},                                 // Louga
        {0x0A, "Matam"},                                 // Matam
        {0x0B, "Saint-Louis"},                           // SaintLouis
        {0x0C, "Sédhiou"},                               // Sedhiou
        {0x0D, "Tambacounda"},                           // Tambacounda
        {0x0E, "Thiès"},                                 // Thies
        {0x0F, "Ziguinchor"},                            // Ziguinchor
        {0x01, "The Gambia"},                            // Default
        {0x02, "Banjul"},                                // Banjul
        {0x03, "Central River"},                         // CentralRiver
        {0x04, "Lower River"},                           // LowerRiver
        {0x05, "North Bank"},                            // NorthBank
        {0x06, "Upper River"},                           // UpperRiver
        {0x07, "Western"},                               // Western
        {0x01, "Cape Verde"},                            // Default
        {0x02, "Santiago"},                              // Santiago
        {0x03, "Boa Vista"},                             // BoaVista
        {0x04, "Brava"},                                 // Brava
        {0x05, "Fogo"},                                  // Fogo
        {0x06, "Maio"},                                  // Maio
        {0x07, "Sal"},                                   // Sal
        {0x08, "Santo Antão"},                           // SantoAntao
        {0x09, "São Nicolau"},                           // SaoNicolau
        {0x0A, "São Vicente"},                           // SaoVicente
        {0x01, "Saint Helena, Ascension and Tristan da Cunha"}, // Default
        {0x02, "Saint Helena"},                                 // SaintHelena
        {0x03, "Ascension Island"},                             // AscensionIsland
        {0x04, "Tristan da Cunha"},                             // TristanDaCunha
        {0x01, "Moldova"},                                      // Default
        {0x02, "Chisinau"},                                     // Chisinau
        {0x03, "Anenii Noi District"},                          // AneniiNoiDistrict
        {0x04, "Balti"},                                        // Balti
        {0x05, "Basarabeasca District"},                        // BasarabeascaDistrict
        {0x06, "Bender"},                                       // Bender
        {0x07, "Briceni District"},                             // BriceniDistrict
        {0x08, "Cahul District"},                               // CahulDistrict
        {0x09, "Calarasi District"},                            // CalarasiDistrict
        {0x0A, "Cantemir District"},                            // CantemirDistrict
        {0x0B, "Causeni District"},                             // CauseniDistrict
        {0x0C, "Cimislia District"},                            // CimisliaDistrict
        {0x0D, "Criuleni District"},                            // CriuleniDistrict
        {0x0E, "Donduseni District"},                           // DonduseniDistrict
        {0x0F, "Drochia District"},                             // DrochiaDistrict
        {0x10, "Dubasari District"},                            // DubasariDistrict
        {0x11, "Edinet District"},                              // EdinetDistrict
        {0x12, "Falesti District"},                             // FalestiDistrict
        {0x13, "Floresti District"},                            // FlorestiDistrict
        {0x14, "Gagauzia"},                                     // Gagauzia
        {0x15, "Glodeni District"},                             // GlodeniDistrict
        {0x16, "Hîncesti District"},                            // HincestiDistrict
        {0x17, "Ialoveni District"},                            // IaloveniDistrict
        {0x18, "Leova District"},                               // LeovaDistrict
        {0x19, "Nisporeni District"},                           // NisporeniDistrict
        {0x1A, "Ocnita District"},                              // OcnitaDistrict
        {0x1B, "Orhei District"},                               // OrheiDistrict
        {0x1C, "Rezina District"},                              // RezinaDistrict
        {0x1D, "Rîscani District"},                             // RiscaniDistrict
        {0x1E, "Sîngerei District"},                            // SingereiDistrict
        {0x1F, "Soldanesti District"},                          // SoldanestiDistrict
        {0x20, "Soroca District"},                              // SorocaDistrict
        {0x21, "Stefan Voda District"},                         // StefanVodaDistrict
        {0x22, "Straseni District"},                            // StraseniDistrict
        {0x23, "Taraclia District"},                            // TaracliaDistrict
        {0x24, "Telenesti District"},                           // TelenestiDistrict
        {0x25, "Transnistria"},                                 // Transnistria
        {0x26, "Ungheni District"},                             // UngheniDistrict
        {0x01, "Ukraine"},                                      // Default
        {0x02, "Kiev Oblast"},                                  // KievOblast
        {0x02, "Kyiv Oblast"},                                  // KyivOblast
        {0x03, "Autonomous Republic of Crimea"},                // AutonomousRepublicOfCrimea
        {0x04, "Cherkasy Oblast"},                              // CherkasyOblast
        {0x05, "Chernihiv Oblast"},                             // ChernihivOblast
        {0x06, "Chernivtsi Oblast"},                            // ChernivtsiOblast
        {0x07, "Dnipropetrovsk Oblast"},                        // DnipropetrovskOblast
        {0x08, "Donetsk Oblast"},                               // DonetskOblast
        {0x09, "Ivano-Frankivsk Oblast"},                       // IvanoFrankivskOblast
        {0x0A, "Kharkiv Oblast"},                               // KharkivOblast
        {0x0B, "Kherson Oblast"},                               // KhersonOblast
        {0x0C, "Khmelnytskyi Oblast"},                          // KhmelnytskyiOblast
        {0x0D, "Kirovohrad Oblast"},                            // KirovohradOblast
        {0x0E, "Luhansk Oblast"},                               // LuhanskOblast
        {0x0F, "Lviv Oblast"},                                  // LvivOblast
        {0x10, "Mykolaiv Oblast"},                              // MykolaivOblast
        {0x11, "Odessa Oblast"},                                // OdessaOblast
        {0x12, "Poltava Oblast"},                               // PoltavaOblast
        {0x13, "Rivne Oblast"},                                 // RivneOblast
        {0x14, "Sevastopol"},                                   // Sevastopol
        {0x15, "Sumy Oblast"},                                  // SumyOblast
        {0x16, "Ternopil Oblast"},                              // TernopilOblast
        {0x17, "Vinnytsia Oblast"},                             // VinnytsiaOblast
        {0x18, "Volyn Oblast"},                                 // VolynOblast
        {0x19, "Zakarpattia Oblast"},                           // ZakarpattiaOblast
        {0x1A, "Zaporizhia Oblast"},                            // ZaporizhiaOblast
        {0x1B, "Zhytomyr Oblast"},                              // ZhytomyrOblast
        {0x01, "Cameroon"},                                     // Default
        {0x02, "Central Cameroon"},                             // CentralCameroon
        {0x03, "Adamawa"},                                      // Adamawa
        {0x04, "East Cameroon"},                                // EastCameroon
        {0x05, "Far North Cameroon"},                           // FarNorthCameroon
        {0x06, "Littoral Cameroon"},                            // LittoralCameroon
        {0x07, "North Cameroon"},                               // NorthCameroon
        {0x08, "Northwest Cameroon"},                           // NorthwestCameroon
        {0x09, "South Cameroon"},                               // SouthCameroon
        {0x0A, "Southwest Cameroon"},                           // SouthwestCameroon
        {0x0B, "West Cameroon"},                                // WestCameroon
        {0x01, "Central African Republic"},                     // Default
        {0x02, "Bangui"},                                       // Bangui
        {0x03, "Bamingui-Bangoran"},                            // BaminguiBangoran
        {0x04, "Basse-Kotto"},                                  // BasseKotto
        {0x05, "Haut-Mbomou"},                                  // HautMbomou
        {0x06, "Haute-Kotto"},                                  // HauteKotto
        {0x07, "Kémo"},                                         // Kemo
        {0x08, "Lobaye"},                                       // Lobaye
        {0x09, "Mambéré-Kadéï"},                                // MambereKadei
        {0x0A, "Mbomou"},                                       // Mbomou
        {0x0B, "Nana-Grébizi"},                                 // NanaGrebizi
        {0x0C, "Nana-Mambéré"},                                 // NanaMambere
        {0x0D, "Ombella-M'Poko"},                               // OmbellaMPoko
        {0x0E, "Ouaka"},                                        // Ouaka
        {0x0F, "Ouham"},                                        // Ouham
        {0x10, "Ouham-Pendé"},                                  // OuhamPende
        {0x11, "Sangha-Mbaéré"},                                // SanghaMbaere
        {0x12, "Vakaga"},                                       // Vakaga
        {0x01, "Democratic Republic of the Congo"},             // Default
        {0x02, "Kinshasa"},                                     // Kinshasa
        {0x03, "Bas-Uele"},                                     // BasUele
        {0x04, "Équateur"},                                     // Equateur
        {0x05, "Haut-Katanga Province"},                        // HautKatangaProvince
        {0x06, "Haut-Lomami"},                                  // HautLomami
        {0x07, "Haut-Uele"},                                    // HautUele
        {0x08, "Ituri Province"},                               // IturiProvince
        {0x09, "Kasaï-Central"},                                // KasaiCentral
        {0x0A, "Kasaï-Oriental"},                               // KasaiOriental
        {0x0B, "Kasaï Province"},                               // KasaiProvince
        {0x0C, "Kongo Central"},                                // KongoCentral
        {0x0D, "Kwango"},                                       // Kwango
        {0x0E, "Kwilu Province"},                               // KwiluProvince
        {0x0F, "Lomami Province"},                              // LomamiProvince
        {0x10, "Lualaba Province"},                             // LualabaProvince
        {0x11, "Mai-Ndombe Province"},                          // MaiNdombeProvince
        {0x12, "Maniema"},                                      // Maniema
        {0x13, "Mongala"},                                      // Mongala
        {0x14, "Nord-Ubangi"},                                  // NordUbangi
        {0x15, "North Kivu"},                                   // NorthKivu
        {0x16, "Sankuru"},                                      // Sankuru
        {0x17, "South Kivu"},                                   // SouthKivu
        {0x18, "Sud-Ubangi"},                                   // SudUbangi
        {0x19, "Tanganyika Province"},                          // TanganyikaProvince
        {0x1A, "Tshopo"},                                       // Tshopo
        {0x1B, "Tshuapa"},                                      // Tshuapa
        {0x01, "Republic of the Congo"},                        // Default
        {0x02, "Brazzaville"},                                  // Brazzaville
        {0x03, "Bouenza"},                                      // Bouenza
        {0x04, "Cuvette"},                                      // Cuvette
        {0x06, "Cuvette-Ouest"},                                // CuvetteOuest
        {0x07, "Kouilou"},                                      // Kouilou
        {0x08, "Lékoumou"},                                     // Lekoumou
        {0x09, "Likouala"},                                     // Likouala
        {0x0A, "Niari"},                                        // Niari
        {0x0B, "Plateaux"},                                     // Plateaux
        {0x0C, "Pointe-Noire"},                                 // PointeNoire
        {0x0D, "Pool"},                                         // Pool
        {0x0E, "Sangha"},                                       // Sangha
        {0x01, "Equatorial Guinea"},                            // Default
        {0x02, "Insular Region"},                               // InsularRegion
        {0x03, "Continental Region"},                           // ContinentalRegion
        {0x01, "Gabon"},                                        // Default
        {0x02, "Estuaire"},                                     // Estuaire
        {0x03, "Haut-Ogooué"},                                  // HautOgooue
        {0x04, "Moyen-Ogooué"},                                 // MoyenOgooue
        {0x05, "Ngounié"},                                      // Ngounie
        {0x06, "Nyanga"},                                       // Nyanga
        {0x07, "Ogooué-Ivindo"},                                // OgooueIvindo
        {0x08, "Ogooué-Lolo"},                                  // OgooueLolo
        {0x09, "Ogooué-Maritime"},                              // OgooueMaritime
        {0x0A, "Woleu-Ntem"},                                   // WoleuNtem
        {0x01, "São Tomé and Príncipe"},                        // Default
        {0x02, "São Tomé"},                                     // SaoTome
        {0x03, "Príncipe"},                                     // Principe
        {0x01, "Algeria"},                                      // Default
        {0x02, "Algiers Province"},                             // AlgiersProvince
        {0x03, "Adrar Province"},                               // AdrarProvince
        {0x04, "Aïn Defla Province"},                           // AinDeflaProvince
        {0x05, "Aïn Témouchent Province"},                      // AinTemouchentProvince
        {0x06, "Annaba Province"},                              // AnnabaProvince
        {0x07, "Batna Province"},                               // BatnaProvince
        {0x08, "Béchar Province"},                              // BecharProvince
        {0x09, "Bejaia Province"},                              // BejaiaProvince
        {0x0A, "Biskra Province"},                              // BiskraProvince
        {0x0B, "Blida Province"},                               // BlidaProvince
        {0x0C, "Bordj Bou Arréridj Province"},                  // BordjBouArreridjProvince
        {0x0D, "Bouïra Province"},                              // BouiraProvince
        {0x0E, "Boumerdès Province"},                           // BoumerdesProvince
        {0x0F, "Chlef Province"},                               // ChlefProvince
        {0x10, "Constantine Province"},                         // ConstantineProvince
        {0x11, "Djelfa Province"},                              // DjelfaProvince
        {0x12, "El Bayadh Province"},                           // ElBayadhProvince
        {0x13, "El Oued Province"},                             // ElOuedProvince
        {0x14, "El Taref Province"},                            // ElTarefProvince
        {0x15, "Ghardaïa Province"},                            // GhardaiaProvince
        {0x16, "Guelma Province"},                              // GuelmaProvince
        {0x17, "Illizi Province"},                              // IlliziProvince
        {0x18, "Jijel Province"},                               // JijelProvince
        {0x19, "Khenchela Province"},                           // KhenchelaProvince
        {0x1A, "Laghouat Province"},                            // LaghouatProvince
        {0x1B, "M'Sila Province"},                              // MSilaProvince
        {0x1C, "Mascara Province"},                             // MascaraProvince
        {0x1D, "Médéa Province"},                               // MedeaProvince
        {0x1E, "Mila Province"},                                // MilaProvince
        {0x1F, "Mostaganem Province"},                          // MostaganemProvince
        {0x20, "Naâma Province"},                               // NaamaProvince
        {0x21, "Oran Province"},                                // OranProvince
        {0x22, "Ouargla Province"},                             // OuarglaProvince
        {0x23, "Oum El Bouaghi Province"},                      // OumElBouaghiProvince
        {0x24, "Relizane Province"},                            // RelizaneProvince
        {0x25, "Saïda Province"},                               // SaidaProvince
        {0x26, "Sétif Province"},                               // SetifProvince
        {0x27, "Sidi Bel Abbès Province"},                      // SidiBelAbbesProvince
        {0x28, "Skikda Province"},                              // SkikdaProvince
        {0x29, "Souk Ahras Province"},                          // SoukAhrasProvince
        {0x2A, "Tamanrasset Province"},                         // TamanrassetProvince
        {0x2B, "Tébessa Province"},                             // TebessaProvince
        {0x2C, "Tiaret Province"},                              // TiaretProvince
        {0x2D, "Tindouf Province"},                             // TindoufProvince
        {0x2E, "Tipaza Province"},                              // TipazaProvince
        {0x2F, "Tissemsilt Province"},                          // TissemsiltProvince
        {0x30, "Tizi Ouzou Province"},                          // TiziOuzouProvince
        {0x31, "Tlemcen Province"},                             // TlemcenProvince
        {0x01, "Ethiopia"},                                     // Default
        {0x02, "Oromia Region"},                                // OromiaRegion
        {0x03, "Afar Region"},                                  // AfarRegion
        {0x04, "Amhara Region"},                                // AmharaRegion
        {0x05, "Benishangul-Gumuz Region"},                     // BenishangulGumuzRegion
        {0x06, "Dire Dawa"},                                    // DireDawa
        {0x07, "Gambela Region"},                               // GambelaRegion
        {0x08, "Harari Region"},                                // HarariRegion
        {0x09, "Somali Region"},                                // SomaliRegion
        {0x0A, "Southern Nations, Nationalities, and Peoples' Region"}, // SouthernNationsNationalitiesAndPeoplesRegion
        {0x0B, "Tigray Region"},                                        // TigrayRegion
        {0x01, "Libya"},                                                // Default
        {0x02, "Tripolitania"},                                         // Tripolitania
        {0x02, "Tripoli District"},                                     // TripoliDistrict
        {0x03, "Cyrenaica"},                                            // Cyrenaica
        {0x03, "Butnan District"},                                      // ButnanDistrict
        {0x04, "Fezzan"},                                               // Fezzan
        {0x04, "Derna District"},                                       // DernaDistrict
        {0x05, "Jabal al Akhdar"},                                      // JabalAlAkhdar
        {0x06, "Marj District"},                                        // MarjDistrict
        {0x07, "Benghazi District"},                                    // BenghaziDistrict
        {0x08, "Al Wahat District"},                                    // AlWahatDistrict
        {0x09, "Kufra District"},                                       // KufraDistrict
        {0x0A, "Sirte District"},                                       // SirteDistrict
        {0x0B, "Misrata District"},                                     // MisrataDistrict
        {0x0C, "Murqub District"},                                      // MurqubDistrict
        {0x0D, "Jafara District"},                                      // JafaraDistrict
        {0x0E, "Zawiya District"},                                      // ZawiyaDistrict
        {0x0F, "Nuqat al Khams District"},                              // NuqatAlKhamsDistrict
        {0x10, "Jabal al Gharbi District"},                             // JabalAlGharbiDistrict
        {0x11, "Nalut District"},                                       // NalutDistrict
        {0x12, "Jufra District"},                                       // JufraDistrict
        {0x13, "Wadi al Shatii District"},                              // WadiAlShatiiDistrict
        {0x14, "Sabha District"},                                       // SabhaDistrict
        {0x15, "Wadi al Hayaa District"},                               // WadiAlHayaaDistrict
        {0x16, "Ghat District"},                                        // GhatDistrict
        {0x17, "Murzuq District"},                                      // MurzuqDistrict
        {0x01, "Morocco"},                                              // Default
        {0x02, "Rabat-Salé-Kénitra"},                                   // RabatSaleKenitra
        {0x03, "Béni Mellal-Khénifra"},                                 // BeniMellalKhenifra
        {0x04, "Casablanca-Settat"},                                    // CasablancaSettat
        {0x05, "Dakhla-Oued Ed-Dahab"},                                 // DakhlaOuedEdDahab
        {0x06, "Drâa-Tafilalet"},                                       // DraaTafilalet
        {0x07, "Fès-Meknès"},                                           // FesMeknes
        {0x08, "Guelmim-Oued Noun"},                                    // GuelmimOuedNoun
        {0x09, "Laâyoune-Sakia El Hamra"},                              // LaayouneSakiaElHamra
        {0x0A, "Marrakesh-Safi"},                                       // MarrakeshSafi
        {0x0B, "Oriental"},                                             // Oriental
        {0x0C, "Souss-Massa"},                                          // SoussMassa
        {0x0D, "Tanger-Tetouan-Al Hoceima"},                            // TangerTetouanAlHoceima
        {0x01, "South Sudan"},                                          // Default
        {0x02, "Equatoria"},                                            // Equatoria
        {0x03, "Bahr el Ghazal"},                                       // BahrElGhazal
        {0x04, "Greater Upper Nile"},                                   // GreaterUpperNile
        {0x01, "Tunisia"},                                              // Default
        {0x02, "Tunis Governorate"},                                    // TunisGovernorate
        {0x03, "Ariana Governorate"},                                   // ArianaGovernorate
        {0x04, "Béja Governorate"},                                     // BejaGovernorate
        {0x05, "Ben Arous Governorate"},                                // BenArousGovernorate
        {0x06, "Bizerte Governorate"},                                  // BizerteGovernorate
        {0x07, "Gabès Governorate"},                                    // GabesGovernorate
        {0x08, "Gafsa Governorate"},                                    // GafsaGovernorate
        {0x09, "Jendouba Governorate"},                                 // JendoubaGovernorate
        {0x0A, "Kairouan Governorate"},                                 // KairouanGovernorate
        {0x0B, "Kasserine Governorate"},                                // KasserineGovernorate
        {0x0C, "Kebili Governorate"},                                   // KebiliGovernorate
        {0x0D, "Kef Governorate"},                                      // KefGovernorate
        {0x0E, "Mahdia Governorate"},                                   // MahdiaGovernorate
        {0x0F, "Manouba Governorate"},                                  // ManoubaGovernorate
        {0x10, "Medenine Governorate"},                                 // MedenineGovernorate
        {0x11, "Monastir Governorate"},                                 // MonastirGovernorate
        {0x12, "Nabeul Governorate"},                                   // NabeulGovernorate
        {0x13, "Sfax Governorate"},                                     // SfaxGovernorate
        {0x14, "Sidi Bouzid Governorate"},                              // SidiBouzidGovernorate
        {0x15, "Siliana Governorate"},                                  // SilianaGovernorate
        {0x16, "Sousse Governorate"},                                   // SousseGovernorate
        {0x17, "Tataouine Governorate"},                                // TataouineGovernorate
        {0x18, "Tozeur Governorate"},                                   // TozeurGovernorate
        {0x19, "Zaghouan Governorate"},                                 // ZaghouanGovernorate
        {0x01, "Sahrawi Arab Democratic Republic"},                     // Default
        {0x02, "Tifariti"},                                             // Tifariti
        {0x02, "El Aaiún"},                                             // ElAaiun
        {0x03, "Agounit"},                                              // Agounit
        {0x03, "Auserd"},                                               // Auserd
        {0x04, "Bir Lehlou"},                                           // BirLehlou
        {0x04, "Dajla"},                                                // Dajla
        {0x05, "Bir Tiguisit"},                                         // BirTiguisit
        {0x05, "Esmara"},                                               // Esmara
        {0x06, "Dougaj"},                                               // Dougaj
        {0x07, "Meharrize"},                                            // Meharrize
        {0x08, "Mijek"},                                                // Mijek
        {0x09, "Southern Provinces"},                                   // SouthernProvinces
        {0x0A, "Zug"},                                                  // Zug
        {0x01, "Somaliland"},                                           // Default
        {0x02, "Woqooyi Galbeed"},                                      // WoqooyiGalbeed
        {0x03, "Awdal"},                                                // Awdal
        {0x04, "Sahil"},                                                // Sahil
        {0x05, "Sanaag"},                                               // Sanaag
        {0x06, "Sool"},                                                 // Sool
        {0x07, "Togdheer"},                                             // Togdheer
        {0x01, "Cuba"},                                                 // Default
        {0x02, "La Habana"},                                            // LaHabana
        {0x03, "Artemisa"},                                             // Artemisa
        {0x04, "Granma"},                                               // Granma
        {0x05, "Camagüey"},                                             // Camaguey
        {0x06, "Ciego de Ávila"},                                       // CiegoDeAvila
        {0x07, "Cienfuegos"},                                           // Cienfuegos
        {0x08, "Guantánamo"},                                           // Guantanamo
        {0x09, "Holguín"},                                              // Holguin
        {0x0A, "Las Tunas"},                                            // LasTunas
        {0x0B, "Matanzas"},                                             // Matanzas
        {0x0C, "Isla de la Juventud"},                                  // IslaDeLaJuventud
        {0x0D, "Pinar del Río"},                                        // PinarDelRio
        {0x0E, "Mayabeque"},                                            // Mayabeque
        {0x0F, "Sancti Spíritus"},                                      // SanctiSpiritus
        {0x10, "Villa Clara"},                                          // VillaClara
        {0x11, "Santiago de Cuba"},                                     // SantiagoDeCuba
        {0x01, "Burundi"},                                              // Default
        {0x02, "Eastern"},                                              // Eastern
        {0x03, "Northern"},                                             // Northern
        {0x04, "Southern"},                                             // Southern
        {0x05, "Western"},                                              // Western
        {0x01, "Comoros"},                                              // Default
        {0x02, "Grande Comore"},                                        // GrandeComore
        {0x03, "Anjouan"},                                              // Anjouan
        {0x04, "Mohéli"},                                               // Moheli
        {0x01, "Kenya"},                                                // Default
        {0x02, "Nairobi"},                                              // Nairobi
        {0x03, "Central"},                                              // Central
        {0x04, "Coast"},                                                // Coast
        {0x05, "Eastern"},                                              // Eastern
        {0x06, "North Eastern"},                                        // NorthEastern
        {0x07, "Nyanza"},                                               // Nyanza
        {0x08, "Rift Valley"},                                          // RiftValley
        {0x09, "Western"},                                              // Western
        {0x01, "Madagascar"},                                           // Default
        {0x02, "Analamanga"},                                           // Analamanga
        {0x03, "Alaotra-Mangoro"},                                      // AlaotraMangoro
        {0x04, "Amoron'i Mania"},                                       // AmoronIMania
        {0x05, "Analanjirofo"},                                         // Analanjirofo
        {0x06, "Androy"},                                               // Androy
        {0x07, "Anosy"},                                                // Anosy
        {0x08, "Atsimo-Andrefana"},                                     // AtsimoAndrefana
        {0x09, "Atsimo-Atsinanana"},                                    // AtsimoAtsinanana
        {0x0A, "Atsinanana"},                                           // Atsinanana
        {0x0B, "Betsiboka"},                                            // Betsiboka
        {0x0C, "Boeny"},                                                // Boeny
        {0x0D, "Bongolava"},                                            // Bongolava
        {0x0E, "Diana"},                                                // Diana
        {0x0F, "Haute Matsiatra"},                                      // HauteMatsiatra
        {0x10, "Ihorombe"},                                             // Ihorombe
        {0x11, "Itasy"},                                                // Itasy
        {0x12, "Melaky"},                                               // Melaky
        {0x13, "Menabe"},                                               // Menabe
        {0x14, "Sava"},                                                 // Sava
        {0x15, "Sofia"},                                                // Sofia
        {0x16, "Vakinankaratra"},                                       // Vakinankaratra
        {0x17, "Vatovavy-Fitovinany"},                                  // VatovavyFitovinany
        {0x01, "Malawi"},                                               // Default
        {0x02, "Central Region"},                                       // CentralRegion
        {0x03, "Northern Region"},                                      // NorthernRegion
        {0x04, "Southern Region"},                                      // SouthernRegion
        {0x01, "Mauritius"},                                            // Mauritius
        {0x01, "Rwanda"},                                               // Default
        {0x02, "Kigali Province"},                                      // KigaliProvince
        {0x03, "Eastern Province"},                                     // EasternProvince
        {0x04, "Northern Province"},                                    // NorthernProvince
        {0x05, "Southern Province"},                                    // SouthernProvince
        {0x06, "Western Province"},                                     // WesternProvince
        {0x01, "Seychelles"},                                           // Seychelles
        {0x01, "Tanzania"},                                             // Default
        {0x02, "Dodoma Region"},                                        // DodomaRegion
        {0x03, "Arusha Region"},                                        // ArushaRegion
        {0x04, "Dar es Salaam Region"},                                 // DarEsSalaamRegion
        {0x05, "Geita Region"},                                         // GeitaRegion
        {0x06, "Iringa Region"},                                        // IringaRegion
        {0x07, "Kagera Region"},                                        // KageraRegion
        {0x08, "Katavi Region"},                                        // KataviRegion
        {0x09, "Kigoma Region"},                                        // KigomaRegion
        {0x0A, "Kilimanjaro Region"},                                   // KilimanjaroRegion
        {0x0B, "Lindi Region"},                                         // LindiRegion
        {0x0C, "Manyara Region"},                                       // ManyaraRegion
        {0x0D, "Mara Region"},                                          // MaraRegion
        {0x0E, "Mbeya Region"},                                         // MbeyaRegion
        {0x0F, "Mjini Magharibi Region"},                               // MjiniMagharibiRegion
        {0x10, "Morogoro Region"},                                      // MorogoroRegion
        {0x11, "Mtwara Region"},                                        // MtwaraRegion
        {0x12, "Mwanza Region"},                                        // MwanzaRegion
        {0x13, "Njombe Region"},                                        // NjombeRegion
        {0x14, "Pemba North Region"},                                   // PembaNorthRegion
        {0x15, "Pemba South Region"},                                   // PembaSouthRegion
        {0x16, "Pwani Region"},                                         // PwaniRegion
        {0x17, "Rukwa Region"},                                         // RukwaRegion
        {0x18, "Ruvuma Region"},                                        // RuvumaRegion
        {0x19, "Shinyanga Region"},                                     // ShinyangaRegion
        {0x1A, "Simiyu Region"},                                        // SimiyuRegion
        {0x1B, "Singida Region"},                                       // SingidaRegion
        {0x1C, "Songwe Region"},                                        // SongweRegion
        {0x1D, "Tabora Region"},                                        // TaboraRegion
        {0x1E, "Tanga Region"},                                         // TangaRegion
        {0x1F, "Unguja North Region"},                                  // UngujaNorthRegion
        {0x20, "Unguja South Region"},                                  // UngujaSouthRegion
        {0x01, "Uganda"},                                               // Default
        {0x02, "Central"},                                              // Central
        {0x03, "Eastern"},                                              // Eastern
        {0x04, "Northern"},                                             // Northern
        {0x05, "Western"},                                              // Western
        {0x01, "French Southern and Antarctic Lands"},          // Default
        {0x02, "Scattered Islands in the Indian Ocean"},        // ScatteredIslandsInTheIndianOcean
        {0x03, "Adélie Land"},                                  // AdelieLand
        {0x04, "Crozet Islands"},                               // CrozetIslands
        {0x05, "Île Saint-Paul/Île Amsterdam"},                 // IleSaintPaulIleAmsterdam
        {0x06, "Kerguelen Islands"},                            // KerguelenIslands
        {0x01, "Pitcairn Islands"},                             // PitcairnIslands
        {0x01, "British Antarctic Territory"},                  // Default
        {0x02, "Adelaide Island"},                              // AdelaideIsland
        {0x03, "Alexander Island"},                             // AlexanderIsland
        {0x04, "Brunt Ice Shelf"},                              // BruntIceShelf
        {0x05, "Ellsworth Land"},                               // EllsworthLand
        {0x06, "Graham Land"},                                  // GrahamLand
        {0x07, "Queen Elizabeth Land"},                         // QueenElizabethLand
        {0x08, "Signy Island"},                                 // SignyIsland
        {0x09, "South Orkney Islands"},                         // SouthOrkneyIslands
        {0x0A, "South Shetland Islands"},                       // SouthShetlandIslands
        {0x01, "South Georgia and the South Sandwich Islands"}, // SouthGeorgiaAndTheSouthSandwichIslands
        {0x01, "Federated States of Micronesia"},               // Default
        {0x02, "Pohnpei"},                                      // Pohnpei
        {0x03, "Chuuk"},                                        // Chuuk
        {0x04, "Kosrae"},                                       // Kosrae
        {0x05, "Yap"},                                          // Yap
        {0x01, "Fiji"},                                         // Default
        {0x02, "Central Division"},                             // CentralDivision
        {0x03, "Eastern Division"},                             // EasternDivision
        {0x04, "Northern Division"},                            // NorthernDivision
        {0x05, "Western Division"},                             // WesternDivision
        {0x01, "Kiribati"},                                     // Default
        {0x02, "Gilbert Islands"},                              // GilbertIslands
        {0x03, "Line Islands"},                                 // LineIslands
        {0x04, "Phoenix Islands"},                              // PhoenixIslands
        {0x01, "Marshall Islands"},                             // Default
        {0x02, "Ratak Chain"},                                  // RatakChain
        {0x03, "Ralik Chain"},                                  // RalikChain
        {0x01, "Nauru"},                                        // Nauru
        {0x01, "Palau"},                                        // Default
        {0x02, "Melekeok"},                                     // Melekeok
        {0x03, "Aimeliik"},                                     // Aimeliik
        {0x04, "Airai"},                                        // Airai
        {0x05, "Angaur"},                                       // Angaur
        {0x06, "Hatohobei"},                                    // Hatohobei
        {0x07, "Kayangel"},                                     // Kayangel
        {0x08, "Koror"},                                        // Koror
        {0x09, "Ngaraard"},                                     // Ngaraard
        {0x0A, "Ngarchelong"},                                  // Ngarchelong
        {0x0B, "Ngardmau"},                                     // Ngardmau
        {0x0C, "Ngatpang"},                                     // Ngatpang
        {0x0D, "Ngchesar"},                                     // Ngchesar
        {0x0E, "Ngeremlengui"},                                 // Ngeremlengui
        {0x0F, "Ngiwal"},                                       // Ngiwal
        {0x10, "Peleliu"},                                      // Peleliu
        {0x11, "Sonsorol"},                                     // Sonsorol
        {0x01, "Papua New Guinea"},                             // Default
        {0x02, "Southern Region"},                              // SouthernRegion
        {0x03, "Highlands Region"},                             // HighlandsRegion
        {0x04, "Islands Region"},                               // IslandsRegion
        {0x05, "Momase Region"},                                // MomaseRegion
        {0x01, "Samoa"},                                        // Default
        {0x02, "Upolu"},                                        // Upolu
        {0x03, "Savai'i"},                                      // SavaiI
        {0x01, "Solomon Islands"},                              // Default
        {0x02, "Guadalcanal Province"},                         // GuadalcanalProvince
        {0x03, "Central Province"},                             // CentralProvince
        {0x04, "Choiseul Province"},                            // ChoiseulProvince
        {0x05, "Isabel Province"},                              // IsabelProvince
        {0x06, "Makira-Ulawa Province"},                        // MakiraUlawaProvince
        {0x07, "Malaita Province"},                             // MalaitaProvince
        {0x08, "Rennell and Bellona Province"},                 // RennellAndBellonaProvince
        {0x09, "Temotu Province"},                              // TemotuProvince
        {0x0A, "Western Province"},                             // WesternProvince
        {0x01, "Tokelau"},                                      // Default
        {0x02, "Atafu"},                                        // Atafu
        {0x03, "Fakaofo"},                                      // Fakaofo
        {0x04, "Nukunonu"},                                     // Nukunonu
        {0x01, "Tonga"},                                        // Default
        {0x02, "Tongatapu"},                                    // Tongatapu
        {0x03, "'Eua"},                                         // Eua
        {0x04, "Ha'apai"},                                      // HaApai
        {0x05, "Ongo Niua"},                                    // OngoNiua
        {0x06, "Vava'u"},                                       // VavaU
        {0x01, "Tuvalu"},                                       // Default
        {0x02, "Funafuti"},                                     // Funafuti
        {0x03, "Nanumanga"},                                    // Nanumanga
        {0x04, "Nanumea"},                                      // Nanumea
        {0x05, "Niulakita"},                                    // Niulakita
        {0x06, "Niutao"},                                       // Niutao
        {0x07, "Nui"},                                          // Nui
        {0x08, "Nukufetau"},                                    // Nukufetau
        {0x09, "Nukulaelae"},                                   // Nukulaelae
        {0x0A, "Vaitupu"},                                      // Vaitupu
        {0x01, "Vanuatu"},                                      // Default
        {0x02, "Shefa"},                                        // Shefa
        {0x03, "Malampa"},                                      // Malampa
        {0x04, "Penama"},                                       // Penama
        {0x05, "Sanma"},                                        // Sanma
        {0x06, "Tafea"},                                        // Tafea
        {0x07, "Torba"},                                        // Torba
        {0x01, "Christmas Island"},                             // ChristmasIsland
        {0x01, "Cocos (Keeling) Islands"},                      // Default
        {0x02, "West Island"},                                  // WestIsland
        {0x03, "Home Island"},                                  // HomeIsland
        {0x01, "Puerto Rico"},                                  // PuertoRico
        {0x01, "Greenland"},                                    // Default
        {0x02, "Semersooq"},                                    // Semersooq
        {0x03, "Avannaata"},                                    // Avannaata
        {0x04, "Kujalleq"},                                     // Kujalleq
        {0x05, "Qeqertalik"},                                   // Qeqertalik
        {0x06, "Qeqqata"},                                      // Qeqqata
        {0x01, "Not Set"},                                      // NotSet
}};

const std::array<std::uint16_t, kCountryCount + 1> kSubregionEntryOffsets{
        0,
        48,
        67,
        68,
        72,
        75,
        76,
        111,
        112,
        135,
        136,
        137,
        145,
        170,
        171,
        172,
        173,
        180,
        190,
        218,
        224,
        238,
        242,
        256,
        290,
        298,
        299,
        330,
        353,
        368,
        371,
        372,
        373,
        396,
        407,
        417,
        436,
        451,
        452,
        485,
        486,
        487,
        505,
        516,
        535,
        561,
        576,
        577,
        584,
        595,
        608,
        611,
        669,
        689,
        690,
        716,
        728,
        735,
        748,
        756,
        764,
        773,
        784,
        791,
        839,
        844,
        852,
        856,
        857,
        866,
        879,
        894,
        904,
        908,
        912,
        922,
        951,
        976,
        983,
        998,
        1016,
        1032,
        1056,
        1092,
        1109,
        1123,
        1144,
        1153,
        1193,
        1214,
        1241,
        1252,
        1257,
        1270,
        1285,
        1294,
        1303,
        1325,
        1337,
        1351,
        1365,
        1383,
        1410,
        1427,
        1453,
        1496,
        1587,
        1591,
        1600,
        1606,
        1616,
        1699,
        1704,
        1726,
        1750,
        1801,
        1938,
        1948,
        1959,
        1970,
        1984,
        1996,
        2005,
        2029,
        2048,
        2055,
        2062,
        2081,
        2089,
        2090,
        2091,
        2092,
        2093,
        2094,
        2120,
        2146,
        2165,
        2188,
        2204,
        2219,
        2228,
        2253,
        2287,
        2296,
        2317,
        2322,
        2330,
        2340,
        2354,
        2355,
        2359,
        2360,
        2363,
        2364,
        2365,
        2370,
        2376,
        2377,
        2411,
        2412,
        2489,
        2508,
        2525,
        2528,
        2529,
        2532,
        2571,
        2606,
        2625,
        2633,
        2641,
        2646,
        2653,
        2667,
        2675,
        2710,
        2738,
        2747,
        2756,
        2763,
        2777,
        2792,
        2797,
        2810,
        2816,
        2836,
        2844,
        2853,
        2872,
        2894,
        2895,
        2896,
        2897,
        2903,
        2904,
        2905,
        2909,
        2913,
        2951,
        2970,
        2981,
        2987,
        3000,
        3014,
        3029,
        3045,
        3051,
        3060,
        3065,
        3080,
        3087,
        3097,
        3101,
        3139,
        3167,
        3178,
        3196,
        3223,
        3236,
        3239,
        3249,
        3252,
        3301,
        3312,
        3338,
        3351,
        3355,
        3380,
        3394,
        3401,
        3418,
        3423,
        3427,
        3436,
        3459,
        3463,
        3464,
        3470,
        3471,
        3503,
        3508,
        3514,
        3515,
        3525,
        3526,
        3531,
        3536,
        3540,
        3543,
        3544,
        3561,
        3566,
        3569,
        3579,
        3583,
        3589,
        3599,
        3606,
        3607,
        3610,
        3611,
        3617,
        3618,
};

const std::array<SubregionLookup, 3510> kSubregionLookups{{
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x1B, 26},
        {0x1C, 27},
        {0x1D, 28},
        {0x1E, 29},
        {0x1F, 30},
        {0x20, 31},
        {0x21, 32},
        {0x22, 33},
        {0x23, 34},
        {0x24, 35},
        {0x25, 36},
        {0x26, 37},
        {0x27, 38},
        {0x28, 39},
        {0x29, 40},
        {0x2A, 41},
        {0x2B, 42},
        {0x2C, 43},
        {0x2D, 44},
        {0x2E, 45},
        {0x2F, 46},
        {0x30, 47},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 25},
        {0x1A, 26},
        {0x1B, 27},
        {0x1C, 28},
        {0x1D, 30},
        {0x1E, 31},
        {0x1F, 32},
        {0x20, 33},
        {0x21, 34},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x01, 0},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x01, 0},
        {0x01, 0},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x1B, 26},
        {0x1C, 27},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x1B, 26},
        {0x1C, 27},
        {0x1D, 28},
        {0x1E, 29},
        {0x1F, 30},
        {0x20, 31},
        {0x21, 32},
        {0x22, 33},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x1B, 26},
        {0x1C, 27},
        {0x1D, 28},
        {0x1E, 29},
        {0x1F, 30},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x01, 0},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x1B, 26},
        {0x1C, 27},
        {0x1D, 28},
        {0x1E, 29},
        {0x1F, 30},
        {0x20, 31},
        {0x21, 32},
        {0x01, 0},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x1B, 26},
        {0x1C, 27},
        {0x1D, 28},
        {0x1E, 29},
        {0x1F, 30},
        {0x20, 31},
        {0x21, 32},
        {0x22, 33},
        {0x23, 34},
        {0x24, 35},
        {0x25, 36},
        {0x26, 37},
        {0x27, 38},
        {0x28, 39},
        {0x29, 40},
        {0x2A, 41},
        {0x2B, 42},
        {0x2C, 43},
        {0x2D, 44},
        {0x2E, 45},
        {0x2F, 46},
        {0x30, 47},
        {0x31, 48},
        {0x32, 49},
        {0x33, 50},
        {0x34, 51},
        {0x35, 52},
        {0x36, 53},
        {0x37, 54},
        {0x38, 55},
        {0x39, 56},
        {0x3A, 57},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x1B, 26},
        {0x1C, 27},
        {0x1D, 28},
        {0x1E, 29},
        {0x1F, 30},
        {0x20, 31},
        {0x21, 32},
        {0x22, 33},
        {0x23, 34},
        {0x24, 35},
        {0x25, 36},
        {0x26, 37},
        {0x27, 38},
        {0x28, 39},
        {0x29, 40},
        {0x2A, 41},
        {0x2B, 42},
        {0x2C, 43},
        {0x2D, 44},
        {0x2E, 45},
        {0x2F, 46},
        {0x30, 47},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 5},
        {0x06, 6},
        {0x07, 8},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x1B, 26},
        {0x1C, 27},
        {0x1D, 28},
        {0x01, 0},
        {0x02, 1},
        {0x03, 3},
        {0x04, 5},
        {0x05, 7},
        {0x06, 9},
        {0x07, 10},
        {0x08, 11},
        {0x09, 12},
        {0x0A, 13},
        {0x0B, 14},
        {0x0C, 15},
        {0x0D, 16},
        {0x0E, 17},
        {0x0F, 18},
        {0x10, 19},
        {0x11, 20},
        {0x12, 21},
        {0x13, 22},
        {0x14, 23},
        {0x15, 24},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x01, 0},
        {0x02, 1},
        {0x03, 3},
        {0x04, 5},
        {0x05, 7},
        {0x06, 9},
        {0x07, 10},
        {0x08, 11},
        {0x09, 12},
        {0x0A, 13},
        {0x0B, 14},
        {0x0C, 15},
        {0x0D, 16},
        {0x0E, 17},
        {0x0F, 18},
        {0x10, 19},
        {0x11, 20},
        {0x12, 21},
        {0x13, 22},
        {0x14, 23},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 20},
        {0x15, 21},
        {0x16, 22},
        {0x17, 23},
        {0x18, 24},
        {0x19, 25},
        {0x1A, 26},
        {0x1B, 27},
        {0x1C, 28},
        {0x1D, 29},
        {0x1E, 30},
        {0x1F, 31},
        {0x20, 32},
        {0x21, 33},
        {0x22, 34},
        {0x23, 35},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 4},
        {0x05, 6},
        {0x06, 8},
        {0x07, 10},
        {0x08, 12},
        {0x09, 14},
        {0x0A, 16},
        {0x0B, 17},
        {0x0C, 18},
        {0x0D, 19},
        {0x0E, 20},
        {0x0F, 21},
        {0x10, 22},
        {0x11, 23},
        {0x12, 24},
        {0x13, 25},
        {0x14, 26},
        {0x15, 27},
        {0x16, 28},
        {0x17, 29},
        {0x18, 30},
        {0x19, 31},
        {0x1A, 32},
        {0x1B, 33},
        {0x1C, 34},
        {0x1D, 35},
        {0x1E, 36},
        {0x1F, 37},
        {0x20, 38},
        {0x21, 39},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x1B, 26},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x01, 0},
        {0x02, 1},
        {0x03, 3},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 9},
        {0x0A, 10},
        {0x0B, 12},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 4},
        {0x05, 6},
        {0x06, 7},
        {0x07, 8},
        {0x08, 9},
        {0x09, 10},
        {0x0A, 11},
        {0x0B, 12},
        {0x0C, 13},
        {0x0D, 14},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x01, 0},
        {0x02, 1},
        {0x03, 3},
        {0x04, 5},
        {0x05, 6},
        {0x06, 7},
        {0x07, 8},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 6},
        {0x07, 7},
        {0x08, 8},
        {0x09, 9},
        {0x0A, 10},
        {0x0B, 11},
        {0x0C, 12},
        {0x0D, 13},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x01, 0},
        {0x02, 1},
        {0x03, 3},
        {0x04, 5},
        {0x05, 7},
        {0x06, 9},
        {0x07, 11},
        {0x08, 12},
        {0x09, 13},
        {0x0A, 14},
        {0x0B, 15},
        {0x0C, 16},
        {0x0D, 17},
        {0x0E, 18},
        {0x0F, 19},
        {0x10, 20},
        {0x11, 21},
        {0x12, 22},
        {0x13, 23},
        {0x14, 24},
        {0x15, 25},
        {0x16, 26},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 4},
        {0x05, 6},
        {0x06, 8},
        {0x07, 10},
        {0x08, 11},
        {0x09, 13},
        {0x0A, 14},
        {0x0B, 15},
        {0x0C, 16},
        {0x0D, 17},
        {0x0E, 18},
        {0x0F, 19},
        {0x10, 20},
        {0x11, 21},
        {0x12, 22},
        {0x13, 23},
        {0x14, 24},
        {0x15, 25},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x1B, 26},
        {0x1C, 27},
        {0x1D, 28},
        {0x1E, 29},
        {0x1F, 30},
        {0x20, 31},
        {0x21, 32},
        {0x22, 33},
        {0x23, 34},
        {0x24, 35},
        {0x25, 36},
        {0x26, 37},
        {0x27, 38},
        {0x28, 39},
        {0x29, 40},
        {0x2A, 41},
        {0x2B, 42},
        {0x01, 0},
        {0x02, 1},
        {0x03, 3},
        {0x04, 5},
        {0x05, 7},
        {0x06, 9},
        {0x07, 11},
        {0x08, 13},
        {0x09, 15},
        {0x0A, 16},
        {0x0B, 17},
        {0x0C, 18},
        {0x0D, 19},
        {0x0E, 20},
        {0x0F, 21},
        {0x10, 22},
        {0x11, 23},
        {0x12, 24},
        {0x13, 25},
        {0x14, 26},
        {0x15, 27},
        {0x16, 28},
        {0x17, 29},
        {0x18, 30},
        {0x19, 31},
        {0x1A, 32},
        {0x1B, 33},
        {0x1C, 34},
        {0x1D, 35},
        {0x1E, 36},
        {0x1F, 37},
        {0x20, 38},
        {0x21, 39},
        {0x22, 40},
        {0x23, 41},
        {0x24, 42},
        {0x25, 43},
        {0x26, 44},
        {0x27, 45},
        {0x28, 46},
        {0x29, 47},
        {0x2A, 48},
        {0x2B, 49},
        {0x2C, 50},
        {0x2D, 51},
        {0x2E, 52},
        {0x2F, 53},
        {0x30, 54},
        {0x31, 55},
        {0x32, 56},
        {0x33, 57},
        {0x34, 58},
        {0x35, 59},
        {0x36, 60},
        {0x37, 61},
        {0x38, 62},
        {0x39, 63},
        {0x3A, 64},
        {0x3B, 65},
        {0x3C, 66},
        {0x3D, 67},
        {0x3E, 68},
        {0x3F, 69},
        {0x40, 70},
        {0x41, 71},
        {0x42, 72},
        {0x43, 73},
        {0x44, 74},
        {0x45, 75},
        {0x46, 76},
        {0x47, 77},
        {0x48, 78},
        {0x49, 79},
        {0x4A, 80},
        {0x4B, 81},
        {0x4C, 82},
        {0x4D, 83},
        {0x4E, 84},
        {0x4F, 85},
        {0x50, 86},
        {0x51, 87},
        {0x52, 88},
        {0x53, 89},
        {0x54, 90},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 6},
        {0x07, 7},
        {0x08, 8},
        {0x09, 9},
        {0x0A, 10},
        {0x0B, 12},
        {0x0C, 13},
        {0x0D, 15},
        {0x0E, 16},
        {0x0F, 17},
        {0x10, 18},
        {0x11, 19},
        {0x12, 21},
        {0x13, 22},
        {0x14, 23},
        {0x15, 24},
        {0x16, 25},
        {0x17, 26},
        {0x18, 27},
        {0x19, 28},
        {0x1A, 29},
        {0x1B, 30},
        {0x1C, 31},
        {0x1D, 32},
        {0x1E, 33},
        {0x1F, 34},
        {0x20, 35},
        {0x21, 36},
        {0x22, 37},
        {0x23, 38},
        {0x24, 39},
        {0x25, 40},
        {0x26, 41},
        {0x27, 42},
        {0x28, 43},
        {0x29, 44},
        {0x2A, 45},
        {0x2B, 46},
        {0x2C, 47},
        {0x2D, 48},
        {0x2E, 49},
        {0x2F, 50},
        {0x30, 51},
        {0x31, 52},
        {0x32, 53},
        {0x33, 54},
        {0x34, 55},
        {0x35, 56},
        {0x36, 57},
        {0x37, 58},
        {0x38, 59},
        {0x39, 60},
        {0x3A, 61},
        {0x3B, 62},
        {0x3C, 63},
        {0x3D, 64},
        {0x3E, 65},
        {0x3F, 66},
        {0x40, 67},
        {0x41, 68},
        {0x42, 69},
        {0x43, 70},
        {0x44, 71},
        {0x45, 72},
        {0x46, 73},
        {0x47, 74},
        {0x48, 75},
        {0x49, 76},
        {0x4A, 77},
        {0x4B, 78},
        {0x4C, 79},
        {0x4D, 80},
        {0x4E, 81},
        {0x4F, 82},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x1B, 26},
        {0x1C, 27},
        {0x1D, 28},
        {0x1E, 29},
        {0x1F, 30},
        {0x20, 31},
        {0x21, 32},
        {0x22, 33},
        {0x23, 34},
        {0x24, 35},
        {0x25, 36},
        {0x26, 37},
        {0x27, 38},
        {0x28, 39},
        {0x29, 40},
        {0x2A, 41},
        {0x2B, 42},
        {0x2C, 43},
        {0x2D, 44},
        {0x2E, 45},
        {0x2F, 46},
        {0x30, 47},
        {0x31, 48},
        {0x32, 49},
        {0x33, 50},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 8},
        {0x09, 10},
        {0x0A, 12},
        {0x0B, 14},
        {0x0C, 16},
        {0x0D, 18},
        {0x0E, 20},
        {0x0F, 21},
        {0x10, 23},
        {0x11, 24},
        {0x12, 25},
        {0x13, 26},
        {0x14, 27},
        {0x15, 28},
        {0x16, 29},
        {0x17, 30},
        {0x18, 31},
        {0x19, 32},
        {0x1A, 33},
        {0x1B, 34},
        {0x1C, 35},
        {0x1D, 36},
        {0x1E, 37},
        {0x1F, 38},
        {0x20, 39},
        {0x21, 40},
        {0x22, 41},
        {0x23, 42},
        {0x24, 43},
        {0x25, 44},
        {0x26, 45},
        {0x27, 46},
        {0x28, 47},
        {0x29, 48},
        {0x2A, 49},
        {0x2B, 50},
        {0x2C, 51},
        {0x2D, 52},
        {0x2E, 53},
        {0x2F, 54},
        {0x30, 55},
        {0x31, 56},
        {0x32, 57},
        {0x33, 58},
        {0x34, 59},
        {0x36, 60},
        {0x37, 61},
        {0x38, 62},
        {0x39, 63},
        {0x3A, 64},
        {0x3B, 65},
        {0x3C, 66},
        {0x3D, 67},
        {0x3E, 68},
        {0x3F, 69},
        {0x40, 70},
        {0x41, 71},
        {0x42, 72},
        {0x43, 73},
        {0x44, 74},
        {0x45, 75},
        {0x46, 76},
        {0x47, 77},
        {0x48, 78},
        {0x49, 79},
        {0x4A, 80},
        {0x4B, 81},
        {0x4C, 82},
        {0x4D, 83},
        {0x4E, 84},
        {0x4F, 85},
        {0x50, 86},
        {0x51, 87},
        {0x52, 88},
        {0x53, 89},
        {0x54, 90},
        {0x55, 91},
        {0x56, 92},
        {0x57, 93},
        {0x58, 94},
        {0x59, 95},
        {0x5A, 96},
        {0x5B, 97},
        {0x5C, 98},
        {0x5D, 99},
        {0x5E, 100},
        {0x5F, 101},
        {0x60, 102},
        {0x61, 103},
        {0x62, 104},
        {0x63, 105},
        {0x64, 106},
        {0x65, 107},
        {0x66, 108},
        {0x67, 109},
        {0x68, 110},
        {0x69, 111},
        {0x6A, 112},
        {0x6B, 113},
        {0x6C, 114},
        {0x6D, 115},
        {0x6E, 116},
        {0x6F, 117},
        {0x70, 118},
        {0x71, 119},
        {0x72, 120},
        {0x73, 121},
        {0x74, 122},
        {0x75, 123},
        {0x76, 124},
        {0x77, 125},
        {0x78, 126},
        {0x79, 127},
        {0x7A, 128},
        {0x7B, 129},
        {0x7C, 130},
        {0x7D, 131},
        {0x7E, 132},
        {0x7F, 133},
        {0x80, 134},
        {0x81, 135},
        {0x82, 136},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x01, 0},
        {0x01, 0},
        {0x01, 0},
        {0x01, 0},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x01, 0},
        {0x02, 1},
        {0x03, 3},
        {0x04, 5},
        {0x05, 7},
        {0x06, 9},
        {0x07, 11},
        {0x08, 13},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x01, 0},
        {0x02, 1},
        {0x03, 3},
        {0x04, 5},
        {0x05, 7},
        {0x06, 9},
        {0x07, 11},
        {0x08, 13},
        {0x09, 15},
        {0x0A, 17},
        {0x0B, 19},
        {0x0C, 21},
        {0x0D, 23},
        {0x0E, 24},
        {0x01, 0},
        {0x02, 1},
        {0x03, 3},
        {0x04, 5},
        {0x05, 7},
        {0x06, 9},
        {0x07, 11},
        {0x08, 13},
        {0x09, 15},
        {0x0A, 17},
        {0x0B, 19},
        {0x0C, 21},
        {0x0D, 23},
        {0x0E, 25},
        {0x0F, 27},
        {0x10, 29},
        {0x11, 31},
        {0x12, 33},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x01, 0},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x1B, 26},
        {0x1C, 27},
        {0x1D, 28},
        {0x1E, 29},
        {0x1F, 30},
        {0x20, 31},
        {0x21, 32},
        {0x22, 33},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x1B, 26},
        {0x1C, 27},
        {0x1D, 28},
        {0x1E, 29},
        {0x1F, 30},
        {0x20, 31},
        {0x21, 32},
        {0x22, 33},
        {0x23, 34},
        {0x24, 35},
        {0x25, 36},
        {0x26, 37},
        {0x27, 38},
        {0x28, 39},
        {0x29, 40},
        {0x2A, 41},
        {0x2B, 42},
        {0x2C, 43},
        {0x2D, 44},
        {0x2E, 45},
        {0x2F, 46},
        {0x30, 47},
        {0x31, 48},
        {0x32, 49},
        {0x33, 50},
        {0x34, 51},
        {0x35, 52},
        {0x36, 53},
        {0x37, 54},
        {0x38, 55},
        {0x39, 56},
        {0x3A, 57},
        {0x3B, 58},
        {0x3C, 59},
        {0x3D, 60},
        {0x3E, 61},
        {0x3F, 62},
        {0x40, 63},
        {0x41, 64},
        {0x42, 65},
        {0x43, 66},
        {0x44, 67},
        {0x45, 68},
        {0x46, 69},
        {0x47, 70},
        {0x48, 71},
        {0x49, 72},
        {0x4A, 73},
        {0x4B, 74},
        {0x4C, 75},
        {0x4D, 76},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 17},
        {0x12, 18},
        {0x13, 19},
        {0x14, 20},
        {0x15, 21},
        {0x16, 22},
        {0x17, 23},
        {0x18, 24},
        {0x19, 25},
        {0x1A, 26},
        {0x1B, 27},
        {0x1C, 28},
        {0x1D, 29},
        {0x1E, 31},
        {0x1F, 33},
        {0x20, 35},
        {0x21, 37},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x1B, 26},
        {0x1C, 27},
        {0x1D, 28},
        {0x1E, 29},
        {0x1F, 30},
        {0x20, 31},
        {0x21, 32},
        {0x22, 33},
        {0x23, 34},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0C, 10},
        {0x0D, 11},
        {0x0E, 12},
        {0x0F, 13},
        {0x10, 14},
        {0x11, 15},
        {0x12, 16},
        {0x13, 17},
        {0x14, 18},
        {0x15, 19},
        {0x16, 20},
        {0x17, 21},
        {0x18, 22},
        {0x19, 23},
        {0x1A, 24},
        {0x1C, 25},
        {0x1D, 26},
        {0x1E, 27},
        {0x1F, 28},
        {0x20, 29},
        {0x21, 30},
        {0x22, 31},
        {0x23, 32},
        {0x24, 33},
        {0x25, 34},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x1B, 26},
        {0x1C, 27},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x01, 0},
        {0x02, 1},
        {0x03, 3},
        {0x04, 5},
        {0x05, 6},
        {0x06, 7},
        {0x07, 8},
        {0x08, 9},
        {0x09, 10},
        {0x0A, 11},
        {0x0B, 12},
        {0x0C, 13},
        {0x0D, 14},
        {0x0E, 15},
        {0x0F, 16},
        {0x10, 17},
        {0x11, 18},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x01, 0},
        {0x01, 0},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x01, 0},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x1B, 26},
        {0x1C, 27},
        {0x1D, 28},
        {0x1E, 29},
        {0x1F, 30},
        {0x20, 31},
        {0x21, 32},
        {0x22, 33},
        {0x23, 34},
        {0x24, 35},
        {0x25, 36},
        {0x26, 37},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x1B, 26},
        {0x1C, 27},
        {0x1D, 28},
        {0x1E, 29},
        {0x1F, 30},
        {0x20, 31},
        {0x21, 32},
        {0x22, 33},
        {0x23, 34},
        {0x24, 35},
        {0x25, 36},
        {0x26, 37},
        {0x01, 0},
        {0x02, 1},
        {0x03, 3},
        {0x04, 4},
        {0x05, 5},
        {0x06, 6},
        {0x07, 7},
        {0x08, 8},
        {0x09, 9},
        {0x0A, 10},
        {0x0B, 11},
        {0x0C, 12},
        {0x0D, 13},
        {0x0E, 14},
        {0x0F, 15},
        {0x10, 16},
        {0x11, 17},
        {0x12, 18},
        {0x13, 19},
        {0x14, 20},
        {0x15, 21},
        {0x16, 22},
        {0x17, 23},
        {0x18, 24},
        {0x19, 25},
        {0x1A, 26},
        {0x1B, 27},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x1B, 26},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x06, 4},
        {0x07, 5},
        {0x08, 6},
        {0x09, 7},
        {0x0A, 8},
        {0x0B, 9},
        {0x0C, 10},
        {0x0D, 11},
        {0x0E, 12},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x1B, 26},
        {0x1C, 27},
        {0x1D, 28},
        {0x1E, 29},
        {0x1F, 30},
        {0x20, 31},
        {0x21, 32},
        {0x22, 33},
        {0x23, 34},
        {0x24, 35},
        {0x25, 36},
        {0x26, 37},
        {0x27, 38},
        {0x28, 39},
        {0x29, 40},
        {0x2A, 41},
        {0x2B, 42},
        {0x2C, 43},
        {0x2D, 44},
        {0x2E, 45},
        {0x2F, 46},
        {0x30, 47},
        {0x31, 48},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x01, 0},
        {0x02, 1},
        {0x03, 3},
        {0x04, 5},
        {0x05, 7},
        {0x06, 8},
        {0x07, 9},
        {0x08, 10},
        {0x09, 11},
        {0x0A, 12},
        {0x0B, 13},
        {0x0C, 14},
        {0x0D, 15},
        {0x0E, 16},
        {0x0F, 17},
        {0x10, 18},
        {0x11, 19},
        {0x12, 20},
        {0x13, 21},
        {0x14, 22},
        {0x15, 23},
        {0x16, 24},
        {0x17, 25},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x01, 0},
        {0x02, 1},
        {0x03, 3},
        {0x04, 5},
        {0x05, 7},
        {0x06, 9},
        {0x07, 10},
        {0x08, 11},
        {0x09, 12},
        {0x0A, 13},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x12, 17},
        {0x13, 18},
        {0x14, 19},
        {0x15, 20},
        {0x16, 21},
        {0x17, 22},
        {0x18, 23},
        {0x19, 24},
        {0x1A, 25},
        {0x1B, 26},
        {0x1C, 27},
        {0x1D, 28},
        {0x1E, 29},
        {0x1F, 30},
        {0x20, 31},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x0B, 10},
        {0x0C, 11},
        {0x0D, 12},
        {0x0E, 13},
        {0x0F, 14},
        {0x10, 15},
        {0x11, 16},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x08, 7},
        {0x09, 8},
        {0x0A, 9},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x07, 6},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x01, 0},
        {0x01, 0},
        {0x02, 1},
        {0x03, 2},
        {0x04, 3},
        {0x05, 4},
        {0x06, 5},
        {0x01, 0},
}};

const std::array<std::uint16_t, kCountryCount + 1> kSubregionLookupOffsets{
        0,
        48,
        67,
        68,
        72,
        75,
        76,
        109,
        110,
        133,
        134,
        135,
        143,
        168,
        169,
        170,
        171,
        178,
        188,
        216,
        222,
        236,
        240,
        254,
        288,
        296,
        297,
        328,
        351,
        366,
        369,
        370,
        371,
        394,
        405,
        415,
        434,
        449,
        450,
        483,
        484,
        485,
        503,
        514,
        533,
        559,
        574,
        575,
        582,
        593,
        606,
        609,
        667,
        687,
        688,
        714,
        726,
        733,
        746,
        754,
        762,
        771,
        782,
        789,
        837,
        842,
        850,
        854,
        855,
        862,
        875,
        890,
        900,
        904,
        908,
        918,
        947,
        968,
        975,
        990,
        1008,
        1024,
        1044,
        1079,
        1096,
        1110,
        1131,
        1140,
        1173,
        1194,
        1221,
        1232,
        1235,
        1246,
        1259,
        1268,
        1275,
        1297,
        1309,
        1323,
        1336,
        1354,
        1376,
        1393,
        1414,
        1457,
        1541,
        1545,
        1554,
        1560,
        1570,
        1649,
        1654,
        1676,
        1700,
        1751,
        1880,
        1890,
        1901,
        1912,
        1926,
        1938,
        1947,
        1971,
        1990,
        1997,
        2004,
        2023,
        2031,
        2032,
        2033,
        2034,
        2035,
        2036,
        2062,
        2088,
        2107,
        2130,
        2146,
        2154,
        2163,
        2177,
        2195,
        2204,
        2225,
        2230,
        2238,
        2248,
        2262,
        2263,
        2267,
        2268,
        2271,
        2272,
        2273,
        2278,
        2284,
        2285,
        2319,
        2320,
        2397,
        2416,
        2433,
        2436,
        2437,
        2440,
        2473,
        2508,
        2527,
        2535,
        2543,
        2548,
        2555,
        2569,
        2577,
        2612,
        2640,
        2649,
        2658,
        2665,
        2679,
        2694,
        2699,
        2712,
        2718,
        2738,
        2746,
        2755,
        2772,
        2794,
        2795,
        2796,
        2797,
        2803,
        2804,
        2805,
        2809,
        2813,
        2851,
        2870,
        2881,
        2887,
        2900,
        2914,
        2929,
        2945,
        2951,
        2960,
        2965,
        2980,
        2987,
        2997,
        3001,
        3039,
        3066,
        3077,
        3095,
        3122,
        3135,
        3138,
        3148,
        3151,
        3200,
        3211,
        3234,
        3247,
        3251,
        3276,
        3286,
        3293,
        3310,
        3315,
        3319,
        3328,
        3351,
        3355,
        3356,
        3362,
        3363,
        3395,
        3400,
        3406,
        3407,
        3417,
        3418,
        3423,
        3428,
        3432,
        3435,
        3436,
        3453,
        3458,
        3461,
        3471,
        3475,
        3481,
        3491,
        3498,
        3499,
        3502,
        3503,
        3509,
        3510,
};

} // namespace rkg::header::location::detail
