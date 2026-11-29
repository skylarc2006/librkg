#ifndef RKG_SUBREGION_HPP
#define RKG_SUBREGION_HPP

#include <cstdint>
#include <optional>
#include <ostream>
#include <rkg/header/location/Country.hpp>
#include <string_view>
#include <variant>

namespace rkg::header::location {

enum class JapanSubregion : std::uint8_t {
    Default,
    Tokyo,
    Hokkaido,
    Aomori,
    Iwate,
    Miyagi,
    Akita,
    Yamagata,
    Fukushima,
    Ibaraki,
    Tochigi,
    Gunma,
    Saitama,
    Chiba,
    Kanagawa,
    Toyama,
    Ishikawa,
    Fukui,
    Yamanashi,
    Nagano,
    Niigata,
    Gifu,
    Shizuoka,
    Aichi,
    Mie,
    Shiga,
    Kyoto,
    Osaka,
    Hyogo,
    Nara,
    Wakayama,
    Tottori,
    Shimane,
    Okayama,
    Hiroshima,
    Yamaguchi,
    Tokushima,
    Kagawa,
    Ehime,
    Kochi,
    Fukuoka,
    Saga,
    Nagasaki,
    Kumamoto,
    Oita,
    Miyazaki,
    Kagoshima,
    Okinawa,
};

enum class AntarcticaSubregion : std::uint8_t {
    Default,
    QueenMaudLand,
    AdelieLand,
    CoatsLand,
    EllsworthLand,
    EnderbyLand,
    GeorgeVLand,
    GrahamLand,
    KempLand,
    KingEdwardVIILand,
    MacRobertsonLand,
    MarieByrdLand,
    OatesLand,
    PalmerLand,
    PrincessElizabethLand,
    QueenMaryLand,
    VictoriaLand,
    WilhelmIILand,
    WilkesLand,
};

enum class CaribbeanNetherlandsSubregion : std::uint8_t {
    Default,
    Bonaire,
    Saba,
    SintEustatius,
};

enum class FalklandIslandsSubregion : std::uint8_t {
    Default,
    EastFalkland,
    WestFalkland,
};

enum class ScotlandSubregion : std::uint8_t {
    Default,
    Edinburgh,
    Aberdeen,
    Aberdeenshire,
    Angus,
    ArgyllAndBute,
    Clackmannanshire,
    DumfriesAndGalloway,
    Dundee,
    EastAyrshire,
    EastDunbartonshire,
    EastLothian,
    EastRenfrewshire,
    Falkirk,
    Fife,
    Glasgow,
    Highland,
    Inverclyde,
    Midlothian,
    Moray,
    NaHEileananSiar,
    NorthAyrshire,
    NorthLanarkshire,
    OrkneyIslands,
    Orkney,
    PerthAndKinross,
    Renfrewshire,
    ScottishBorders,
    ShetlandIslands,
    Shetland,
    SouthAyrshire,
    SouthLanarkshire,
    Stirling,
    WestDunbartonshire,
    WestLothian,
};

enum class WalesSubregion : std::uint8_t {
    Default,
    Cardiff,
    Anglesey,
    BlaenauGwent,
    Bridgend,
    Caerphilly,
    Carmarthenshire,
    Ceredigion,
    Conwy,
    Denbighshire,
    Flintshire,
    Gwynedd,
    MerthyrTydfil,
    Monmouthshire,
    NeathPortTalbot,
    Newport,
    Pembrokeshire,
    Powys,
    RhonddaCynonTaf,
    Swansea,
    Torfaen,
    ValeOfGlamorgan,
    Wrexham,
};

enum class AntiguaAndBarbudaSubregion : std::uint8_t {
    Default,
    SaintJohn,
    Barbuda,
    SaintGeorge,
    SaintMary,
    SaintPaul,
    SaintPeter,
    SaintPhilip,
};

enum class ArgentinaSubregion : std::uint8_t {
    Default,
    DistritoFederal,
    BuenosAires,
    Catamarca,
    Chaco,
    Chubut,
    Cordoba,
    Corrientes,
    EntreRios,
    Formosa,
    Jujuy,
    LaPampa,
    LaRioja,
    Mendoza,
    Misiones,
    Neuquen,
    RioNegro,
    Salta,
    SanJuan,
    SanLuis,
    SantaCruz,
    SantaFe,
    SantiagoDelEstero,
    TierraDelFuegoAntartidaEIslasDelAtlanticoSur,
    Tucuman,
};

enum class BelizeSubregion : std::uint8_t {
    Default,
    Cayo,
    Belize,
    Corozal,
    OrangeWalk,
    StannCreek,
    Toledo,
};

enum class BoliviaSubregion : std::uint8_t {
    Default,
    LaPaz,
    Chuquisaca,
    Cochabamba,
    ElBeni,
    Oruro,
    Pando,
    Potosi,
    SantaCruz,
    Tarija,
};

enum class BrazilSubregion : std::uint8_t {
    Default,
    DistritoFederal,
    Acre,
    Alagoas,
    Amapa,
    Amazonas,
    Bahia,
    Ceara,
    EspiritoSanto,
    MatoGrossoDoSul,
    Maranhao,
    MatoGrosso,
    MinasGerais,
    Para,
    Paraiba,
    Parana,
    Piaui,
    RioDeJaneiro,
    RioGrandeDoNorte,
    RioGrandeDoSul,
    Rondonia,
    Roraima,
    SantaCatarina,
    SaoPaulo,
    Sergipe,
    Goias,
    Pernambuco,
    Tocantins,
};

enum class BritishVirginIslandsSubregion : std::uint8_t {
    Default,
    Tortola,
    Anegada,
    JostVanDyke,
    VirginGorda,
    Other,
};

enum class CanadaSubregion : std::uint8_t {
    Default,
    Ontario,
    Alberta,
    BritishColumbia,
    Manitoba,
    NewBrunswick,
    Newfoundland,
    NovaScotia,
    PrinceEdwardIsland,
    Quebec,
    Saskatchewan,
    Yukon,
    NorthwestTerritories,
    Nunavut,
};

enum class CaymanIslandsSubregion : std::uint8_t {
    Default,
    GrandCayman,
    CaymanBrac,
    LittleCayman,
};

enum class ChileSubregion : std::uint8_t {
    Default,
    RegionMetropolitana,
    Valparaiso,
    AisenDelGeneralCarlosIbanezDelCampo,
    Antofagasta,
    Araucania,
    Atacama,
    BioBio,
    Coquimbo,
    LibertadorGeneralBernardoOHiggins,
    LosLagos,
    MagallanesYAntarticaChilena,
    Maule,
    Tarapaca,
};

enum class ColombiaSubregion : std::uint8_t {
    Default,
    DistritoCapital,
    Cundinamarca,
    Amazonas,
    Antioquia,
    Arauca,
    Atlantico,
    Bolivar,
    Boyaca,
    Caldas,
    Caqueta,
    Cauca,
    Cesar,
    Choco,
    Cordoba,
    Guaviare,
    Guainia,
    Huila,
    LaGuajira,
    Magdalena,
    Meta,
    Narino,
    NorteDeSantander,
    Putumayo,
    Quindio,
    Risaralda,
    ArchipielagoDeSanAndresProvidenciaYSantaCatalina,
    Santander,
    Sucre,
    Tolima,
    ValleDelCauca,
    Vaupes,
    Vichada,
    Casanare,
};

enum class CostaRicaSubregion : std::uint8_t {
    Default,
    SanJose,
    Alajuela,
    Cartago,
    Guanacaste,
    Heredia,
    Limon,
    Puntarenas,
};

enum class DominicanRepublicSubregion : std::uint8_t {
    Default,
    DistritoNacional,
    Azua,
    Baoruco,
    Barahona,
    Dajabon,
    Duarte,
    Espaillat,
    Independencia,
    LaAltagracia,
    EliasPina,
    LaRomana,
    MariaTrinidadSanchez,
    MonteCristi,
    Pedernales,
    Peravia,
    PuertoPlata,
    Salcedo,
    Samana,
    SanchezRamirez,
    SanJuan,
    SanPedroDeMacoris,
    Santiago,
    SantiagoRodriguez,
    Valverde,
    ElSeibo,
    HatoMayor,
    LaVega,
    MonsenorNouel,
    MontePlata,
    SanCristobal,
};

enum class EcuadorSubregion : std::uint8_t {
    Default,
    Pichincha,
    Galapagos,
    Azuay,
    Bolivar,
    Canar,
    Carchi,
    Chimborazo,
    Cotopaxi,
    ElOro,
    Esmeraldas,
    Guayas,
    Imbabura,
    Loja,
    LosRios,
    Manabi,
    MoronaSantiago,
    Pastaza,
    Tungurahua,
    ZamoraChinchipe,
    Sucumbios,
    Napo,
    Orellana,
};

enum class ElSalvadorSubregion : std::uint8_t {
    Default,
    SanSalvador,
    Ahuachapan,
    Cabanas,
    Chalatenango,
    Cuscatlan,
    LaLibertad,
    LaPaz,
    LaUnion,
    Morazan,
    SanMiguel,
    SantaAna,
    SanVicente,
    Sonsonate,
    Usulutan,
};

enum class FrenchGuianaSubregion : std::uint8_t {
    Default,
    ArrondissementOfCayenne,
    ArrondissementOfSaintLaurentDuMaroni,
};

enum class GuatemalaSubregion : std::uint8_t {
    Default,
    Guatemala,
    AltaVerapaz,
    BajaVerapaz,
    Chimaltenango,
    Chiquimula,
    ElProgreso,
    Escuintla,
    Huehuetenango,
    Izabal,
    Jalapa,
    Jutiapa,
    Peten,
    Quetzaltenango,
    Quiche,
    Retalhuleu,
    Sacatepequez,
    SanMarcos,
    SantaRosa,
    Solola,
    Suchitepequez,
    Totonicapan,
    Zacapa,
};

enum class GuyanaSubregion : std::uint8_t {
    Default,
    DemeraraMahaica,
    BarimaWaini,
    CuyuniMazaruni,
    EastBerbiceCorentyne,
    EssequiboIslandsWestDemerara,
    MahaicaBerbice,
    PomeroonSupenaam,
    PotaroSiparuni,
    UpperDemeraraBerbice,
    UpperTakutuUpperEssequibo,
};

enum class HaitiSubregion : std::uint8_t {
    Default,
    Ouest,
    NordOuest,
    Artibonite,
    Centre,
    GrandAnse,
    Nord,
    NordEst,
    Sud,
    SudEst,
};

enum class HondurasSubregion : std::uint8_t {
    Default,
    FranciscoMorazan,
    Atlantida,
    Choluteca,
    Colon,
    Comayagua,
    Copan,
    Cortes,
    ElParaiso,
    GraciasADios,
    Intibuca,
    IslasDeLaBahia,
    LaPaz,
    Lempira,
    Ocotepeque,
    Olancho,
    SantaBarbara,
    Valle,
    Yoro,
};

enum class JamaicaSubregion : std::uint8_t {
    Default,
    SaintThomas,
    Clarendon,
    Hanover,
    Manchester,
    Portland,
    SaintAndrew,
    SaintAnn,
    SaintCatherine,
    SaintElizabeth,
    SaintJames,
    SaintMary,
    Trelawny,
    Westmoreland,
    KingstonSaintJohn,
};

enum class MexicoSubregion : std::uint8_t {
    Default,
    DistritoFederal,
    Aguascalientes,
    BajaCalifornia,
    BajaCaliforniaSur,
    Campeche,
    Chiapas,
    Chihuahua,
    CoahuilaDeZaragoza,
    Colima,
    Durango,
    Guanajuato,
    Guerrero,
    Hidalgo,
    Jalisco,
    Mexico,
    MichoacanDeOcampo,
    Morelos,
    Nayarit,
    NuevoLeon,
    Oaxaca,
    Puebla,
    QueretaroDeArteaga,
    QuintanaRoo,
    SanLuisPotosi,
    Sinaloa,
    Sonora,
    Tabasco,
    Tamaulipas,
    Tlaxcala,
    VeracruzLlave,
    Yucatan,
    Zacatecas,
};

enum class NicaraguaSubregion : std::uint8_t {
    Default,
    Managua,
    Boaco,
    Carazo,
    Chinandega,
    Chontales,
    Esteli,
    Granada,
    Jinotega,
    Leon,
    Madriz,
    Masaya,
    Matagalpa,
    NuevaSegovia,
    RioSanJuan,
    Rivas,
    AtlanticoNorte,
    AtlanticoSur,
};

enum class PanamaSubregion : std::uint8_t {
    Default,
    Panama,
    BocasDelToro,
    Chiriqui,
    Cocle,
    Colon,
    Darien,
    Herrera,
    LosSantos,
    SanBlas,
    Veraguas,
};

enum class ParaguaySubregion : std::uint8_t {
    Default,
    Central,
    AltoParana,
    Amambay,
    Caaguazu,
    Caazapa,
    Concepcion,
    Cordillera,
    Guaira,
    Itapua,
    Misiones,
    Neembucu,
    Paraguari,
    PresidenteHayes,
    SanPedro,
    Canindeyu,
    Asuncion,
    AltoParaguay,
    Boqueron,
};

enum class PeruSubregion : std::uint8_t {
    Default,
    Lima,
    Amazonas,
    Ancash,
    Apurimac,
    Arequipa,
    Ayacucho,
    Cajamarca,
    Callao,
    Cuzco,
    Huancavelica,
    Huanuco,
    Ica,
    Junin,
    LaLibertad,
    Lambayeque,
    Loreto,
    MadreDeDios,
    Moquegua,
    Pasco,
    Piura,
    Puno,
    SanMartin,
    Tacna,
    Tumbes,
    Ucayali,
};

enum class StKittsAndNevisSubregion : std::uint8_t {
    Default,
    SaintGeorgeBasseterre,
    ChristChurchNicholaTown,
    SaintAnneSandyPoint,
    SaintGeorgeGingerland,
    SaintJamesWindward,
    SaintJohnCapesterre,
    SaintJohnFigtree,
    SaintMaryCayon,
    SaintPaulCapesterre,
    SaintPaulCharlestown,
    SaintPeterBasseterre,
    SaintThomasLowland,
    SaintThomasMiddleIsland,
    TrinityPalmettoPoint,
};

enum class StVincentAndTheGrenadinesSubregion : std::uint8_t {
    Default,
    SaintGeorgeParish,
    CharlotteParish,
    GrenadinesParish,
    SaintAndrewParish,
    SaintDavidParish,
    SaintPatrickParish,
};

enum class SurinameSubregion : std::uint8_t {
    Default,
    Paramaribo,
    Brokopondo,
    Commewijne,
    Coronie,
    Marowijne,
    Nickerie,
    Para,
    Saramacca,
    Sipaliwini,
    Wanica,
};

enum class TrinidadAndTobagoSubregion : std::uint8_t {
    Default,
    PortOfSpain,
    Arima,
    Caroni,
    Mayaro,
    Nariva,
    SaintAndrew,
    SaintDavid,
    SaintGeorge,
    SaintPatrick,
    SanFernando,
    Tobago,
    Victoria,
};

enum class TurksAndCaicosIslandsSubregion : std::uint8_t {
    Default,
    TurksIslands,
    CaicosIslands,
};

enum class UnitedStatesSubregion : std::uint8_t {
    Default,
    DistrictOfColumbia,
    Alaska,
    Alabama,
    Arkansas,
    Arizona,
    California,
    Colorado,
    Connecticut,
    Delaware,
    Florida,
    Georgia,
    Hawaii,
    Iowa,
    Idaho,
    Illinois,
    Indiana,
    Kansas,
    Kentucky,
    Louisiana,
    Massachusetts,
    Maryland,
    Maine,
    Michigan,
    Minnesota,
    Missouri,
    Mississippi,
    Montana,
    NorthCarolina,
    NorthDakota,
    Nebraska,
    NewHampshire,
    NewJersey,
    NewMexico,
    Nevada,
    NewYork,
    Ohio,
    Oklahoma,
    Oregon,
    Pennsylvania,
    RhodeIsland,
    SouthCarolina,
    SouthDakota,
    Tennessee,
    Texas,
    Utah,
    Virginia,
    Vermont,
    Washington,
    Wisconsin,
    WestVirginia,
    Wyoming,
    PuertoRico,
    AmericanSamoa,
    Guam,
    NorthernMarianaIslands,
    UnitedStatesMinorOutlyingIslands,
    USVirginIslands,
};

enum class UruguaySubregion : std::uint8_t {
    Default,
    Montevideo,
    Artigas,
    Canelones,
    CerroLargo,
    Colonia,
    Durazno,
    Flores,
    Florida,
    Lavalleja,
    Maldonado,
    Paysandu,
    RioNegro,
    Rivera,
    Rocha,
    Salto,
    SanJose,
    Soriano,
    Tacuarembo,
    TreintaYTres,
};

enum class VenezuelaSubregion : std::uint8_t {
    Default,
    DistritoFederal,
    Amazonas,
    Anzoategui,
    Apure,
    Aragua,
    Barinas,
    Bolivar,
    Carabobo,
    Cojedes,
    DeltaAmacuro,
    Falcon,
    Guarico,
    Lara,
    Merida,
    Miranda,
    Monagas,
    NuevaEsparta,
    Portuguesa,
    Sucre,
    Tachira,
    Trujillo,
    Yaracuy,
    Zulia,
    DependenciasFederales,
    Vargas,
};

enum class ArmeniaSubregion : std::uint8_t {
    Default,
    Yerevan,
    Aragatsotn,
    Ararat,
    Armavir,
    Gegharkunik,
    Kotayk,
    Lori,
    Shirak,
    Syunik,
    Tavush,
    VayotsDzor,
};

enum class BelarusSubregion : std::uint8_t {
    Default,
    Minsk,
    Brest,
    Gomel,
    Grodno,
    Mogilev,
    Vitebsk,
};

enum class GeorgiaSubregion : std::uint8_t {
    Default,
    Tbilisi,
    Abkhazia,
    Adjara,
    Guria,
    Imereti,
    Kakheti,
    KvemoKartli,
    MtskhetaMtianeti,
    RachaLechkhumiAndKvemoSvaneti,
    SamegreloZemoSvaneti,
    SamtskheJavakheti,
    ShidaKartli,
};

enum class KosovoSubregion : std::uint8_t {
    Default,
    DistrictOfPristina,
    DistrictOfFerizaj,
    DistrictOfGjakova,
    DistrictOfGjilan,
    DistrictOfMitrovica,
    DistrictOfPec,
    DistrictOfPrizren,
};

enum class AbkhaziaSubregion : std::uint8_t {
    Default,
    SukhumiDistrict,
    GagraDistrict,
    GaliDistrict,
    GudautaDistrict,
    GulripshiDistrict,
    OchamchiraDistrict,
    TkvarcheliDistrict,
};

enum class ArtsakhSubregion : std::uint8_t {
    Default,
    Stepanakert,
    AskeranProvince,
    HadrutProvince,
    KashataghProvince,
    MartakertProvince,
    MartuniProvince,
    ShahumyanProvince,
    ShushiProvince,
};

enum class CataloniaSubregion : std::uint8_t {
    Default,
    Barcelona,
    AltPirineu,
    CampDeTarragona,
    CentralCatalonia,
    Girona,
    Ponent,
    Penedes,
    TerresDeLEbre,
    AranValley,
    NorthernCatalonia,
};

enum class NorthernCyprusSubregion : std::uint8_t {
    Default,
    LefkosaDistrict,
    GazimagusaDistrict,
    GirneDistrict,
    GuzelyurtDistrict,
    IskeleDistrict,
    LefkeDistrict,
};

enum class EnglandSubregion : std::uint8_t {
    Default,
    London,
    Bedfordshire,
    Berkshire,
    Bristol,
    Buckinghamshire,
    Cambridgeshire,
    Cheshire,
    Cornwall,
    Cumbria,
    Derbyshire,
    Devon,
    Dorset,
    Durham,
    Essex,
    Gloucestershire,
    Hampshire,
    Herefordshire,
    Hertfordshire,
    IsleOfWight,
    Kent,
    Lancashire,
    Leicestershire,
    Lincolnshire,
    Manchester,
    Merseyside,
    Norfolk,
    Northamptonshire,
    Northumberland,
    Nottinghamshire,
    Oxfordshire,
    Rutland,
    Shropshire,
    Somerset,
    Staffordshire,
    Suffolk,
    Surrey,
    EastSussex,
    WestSussex,
    TyneAndWear,
    Warwickshire,
    WestMidlands,
    Wiltshire,
    Worcestershire,
    EastYorkshire,
    NorthYorkshire,
    SouthYorkshire,
    WestYorkshire,
};

enum class SouthOssetiaSubregion : std::uint8_t {
    Default,
    TskhinvaliDistrict,
    DzauDistrict,
    LeningorDistrict,
    ZnaurDistrict,
};

enum class TransnistriaSubregion : std::uint8_t {
    Default,
    Tiraspol,
    Bender,
    CamencaDistrict,
    DubasariDistrict,
    GrigoriopolDistrict,
    RibnizaDistrict,
    SloboziaDistrict,
};

enum class BougainvilleSubregion : std::uint8_t {
    Default,
    NorthRegion,
    CentralRegion,
    SouthRegion,
};

enum class FaroeIslandsSubregion : std::uint8_t {
    Default,
    Streymoy,
    Eysturoy,
    Nordoyar,
    NordoyarER13,
    Sandoy,
    Suduroy,
    SuduroyER13,
    Vagar,
};

enum class AlbaniaSubregion : std::uint8_t {
    Default,
    Tirana,
    Berat,
    Diber,
    Durres,
    Elbasan,
    Fier,
    Gjirokaster,
    Korce,
    Kukes,
    Lezhe,
    Shkoder,
    Vlore,
};

enum class AustraliaSubregion : std::uint8_t {
    Default,
    AustralianCapitalTerritory,
    NewSouthWales,
    NorthernTerritory,
    Queensland,
    SouthAustralia,
    Tasmania,
    Victoria,
    WesternAustralia,
    AustralianAntarcticTerritory,
    ChristmasIsland,
    CocosKeelingIslands,
    CoralSeaIslands,
    HeardIslandAndMcDonaldIslands,
    NorfolkIsland,
};

enum class AustriaSubregion : std::uint8_t {
    Default,
    Vienna,
    Burgenland,
    Carinthia,
    LowerAustria,
    UpperAustria,
    Salzburg,
    Styria,
    Tyrol,
    Vorarlberg,
};

enum class BelgiumSubregion : std::uint8_t {
    Default,
    BrusselsRegion,
    Flanders,
    Wallonia,
};

enum class BosniaAndHerzegovinaSubregion : std::uint8_t {
    Default,
    FedOfBosniaAndHerzegovina,
    RepublikaSrpska,
    BrckoDistrikt,
};

enum class BotswanaSubregion : std::uint8_t {
    Default,
    SouthEast,
    Central,
    Ghanzi,
    Kgalagadi,
    Kgatleng,
    Kweneng,
    NorthEast,
    NorthWest,
    Southern,
};

enum class BulgariaSubregion : std::uint8_t {
    Default,
    SofiaCity,
    SofiaProvince,
    Blagoevgrad,
    Pleven,
    Vidin,
    Varna,
    Burgas,
    Dobric,
    Gabrovo,
    Haskovo,
    Yambol,
    Kardzhali,
    Kyustendil,
    Lovech,
    Montana,
    Pazardzhik,
    Pernik,
    Plovdiv,
    Razgrad,
    Ruse,
    Silistra,
    Sliven,
    Smolyan,
    StaraZagora,
    Shumen,
    Targovishte,
    VelikoTarnovo,
    Vratsa,
};

enum class CroatiaSubregion : std::uint8_t {
    Default,
    ZagrebRegion,
    Zagreb,
    CentralCroatia,
    Varazdin,
    AdriaticCroatia,
    Istria,
    EastCroatia,
    OsijekBaranja,
    BjelovarBilogora,
    BrodPosavina,
    DubrovnikNeretva,
    Karlovac,
    KoprivnicaKrizevci,
    KrapinaZagorje,
    LikaSenj,
    Medjimurje,
    PozegaSlavonia,
    PrimorjeGorskiKotar,
    SisakMoslavina,
    SplitDalmatia,
    SibenikKnin,
    ViroviticaPodravina,
    VukovarSrijem,
    Zadar,
};

enum class CyprusSubregion : std::uint8_t {
    Default,
    Nicosia,
    Famagusta,
    Kyrenia,
    Larnaca,
    Limassol,
    Paphos,
};

enum class CzechiaSubregion : std::uint8_t {
    Default,
    Prague,
    CentralBohemianRegion,
    SouthBohemianRegion,
    PlzenRegion,
    KarlovyVaryRegion,
    UstiNadLabemRegion,
    LiberecRegion,
    HradecKraloveRegion,
    PardubiceRegion,
    OlomoucRegion,
    MoravianSilesianRegion,
    SouthMoravianRegion,
    ZlinRegion,
    VysocinaRegion,
};

enum class DenmarkSubregion : std::uint8_t {
    Default,
    Copenhagen,
    Frederiksberg,
    CopenhagenCounty,
    Frederiksborg,
    Roskilde,
    WestZealand,
    Storstrom,
    Funen,
    SouthJutland,
    Ribe,
    Vejle,
    Ringkjobing,
    Viborg,
    NorthJutland,
    Arhus,
    Bornholm,
    Greenland,
};

enum class EstoniaSubregion : std::uint8_t {
    Default,
    Harju,
    Hiiu,
    IdaViru,
    Jogeva,
    Jarva,
    Laane,
    LaaneViru,
    Polva,
    Parnu,
    Rapla,
    Saare,
    Tartu,
    Valga,
    Viljandi,
    Voru,
};

enum class FinlandSubregion : std::uint8_t {
    Default,
    SouthernFinland,
    Uusimaa,
    WesternFinland,
    VarsinaisSuomi,
    EasternFinland,
    SouthSavo,
    ProvinceOfOulu,
    NorthOstrobothnia,
    Lapland,
    Aland,
    SouthKarelia,
    SouthOstrobothnia,
    Kainuu,
    KantaHame,
    CentralOstrobothnia,
    KeskiSuomi,
    Kymenlaakso,
    Pirkanmaa,
    Ostrobothnia,
    NorthKarelia,
    NorthSavo,
    PaijatHame,
    Satakunta,
};

enum class FranceSubregion : std::uint8_t {
    Default,
    IleDeFrance,
    Alsace,
    Aquitaine,
    Auvergne,
    LowerNormandy,
    Burgundy,
    Brittany,
    CentreLoireValley,
    ChampagneArdenne,
    Corsica,
    FrancheComte,
    UpperNormandy,
    LanguedocRoussillon,
    Limousin,
    Lorraine,
    MidiPyrenees,
    NordPasDeCalais,
    WesternLoireValley,
    PaysDeLaLoire,
    Picardy,
    PoitouCharentes,
    ProvenceAlpesCoteDAzur,
    RhoneAlpes,
    Guadeloupe,
    Martinique,
    FrenchGuiana,
    Reunion,
    Mayotte,
    AuvergneRhoneAlpes,
    BourgogneFrancheComte,
    GrandEst,
    HautsDeFrance,
    Normandy,
    NewAquitaine,
    OccitaniaNorthernCatalonia,
};

enum class GermanySubregion : std::uint8_t {
    Default,
    Berlin,
    Hesse,
    BadenWurttemberg,
    Bavaria,
    Brandenburg,
    Bremen,
    Hamburg,
    MecklenburgWesternPomerania,
    LowerSaxony,
    NorthRhineWestphalia,
    RhinelandPalatinate,
    Saarland,
    Saxony,
    SaxonyAnhalt,
    SchleswigHolstein,
    Thuringia,
};

enum class GreeceSubregion : std::uint8_t {
    Default,
    Attica,
    CentralGreece,
    CentralMacedonia,
    Crete,
    EastMacedoniaAndThrace,
    Epirus,
    IonianIslands,
    NorthAegean,
    Peloponnese,
    SouthAegean,
    Thessaly,
    WestGreece,
    WestMacedonia,
};

enum class HungarySubregion : std::uint8_t {
    Default,
    Budapest,
    BacsKiskun,
    Baranya,
    Bekes,
    BorsodAbaujZemplen,
    Csongrad,
    Fejer,
    GyorMosonSopron,
    HajduBihar,
    Heves,
    JaszNagykunSzolnok,
    KomaromEsztergom,
    Nograd,
    Pest,
    Somogy,
    SzabolcsSzatmarBereg,
    Tolna,
    Vas,
    Veszprem,
    Zala,
};

enum class IcelandSubregion : std::uint8_t {
    Default,
    CapitalRegion,
    Eastland,
    NorthlandEast,
    NorthlandWest,
    Southland,
    SouthernPeninsula,
    WesternFjords,
    Westland,
};

enum class IrelandSubregion : std::uint8_t {
    Default,
    Dublin,
    Border,
    Louth,
    West,
    Galway,
    Midland,
    Westmeath,
    MidEast,
    Kildare,
    MidWest,
    Limerick,
    SouthEast,
    Waterford,
    SouthWest,
    Cork,
    Carlow,
    Cavan,
    Clare,
    Donegal,
    Kerry,
    Kilkenny,
    Laois,
    Leitrim,
    Longford,
    Mayo,
    Meath,
    Monaghan,
    Offaly,
    Roscommon,
    Sligo,
    Tipperary,
    Wexford,
    Wicklow,
    Antrim,
    Armagh,
    Derry,
    Down,
    Fermanagh,
    Tyrone,
};

enum class ItalySubregion : std::uint8_t {
    Default,
    Lazio,
    AostaValley,
    Piedmont,
    Liguria,
    Lombardy,
    TrentinoSouthTyrol,
    Veneto,
    FriuliVeneziaGiulia,
    EmiliaRomagna,
    Tuscany,
    Umbria,
    Marche,
    Abruzzo,
    Molise,
    Campania,
    Apulia,
    Basilicata,
    Calabria,
    Sicily,
    Sardinia,
};

enum class LatviaSubregion : std::uint8_t {
    Default,
    Riga,
    Kuldiga,
    Liepaja,
    Talsi,
    Ventspils,
    Saldus,
    Tukums,
    Aizkraukle,
    Aluksne,
    Cesis,
    Gulbene,
    Madona,
    Limbazi,
    Ogre,
    Valka,
    Valmiera,
    Balvi,
    Daugavpils,
    Jekabpils,
    Kraslava,
    Ludza,
    Preili,
    Rezekne,
    Bauska,
    Dobele,
    Jelgava,
};

enum class LesothoSubregion : std::uint8_t {
    Default,
    Maseru,
    Berea,
    ButhaButhe,
    Leribe,
    Mafeteng,
    MohaleSHoek,
    Mokhotlong,
    QachaSNek,
    Quthing,
    ThabaTseka,
};

enum class LiechtensteinSubregion : std::uint8_t {
    Default,
    UpperCountry,
    Oberland,
    LowerCountry,
    Unterland,
};

enum class LithuaniaSubregion : std::uint8_t {
    Default,
    Vilnius,
    Alytus,
    Kaunas,
    Klaipeda,
    Marijampole,
    Panevezys,
    SiauliaiVanilla,
    Siauliai,
    Taurage,
    TelsiaiVanilla,
    Telsiai,
    Utena,
};

enum class LuxembourgSubregion : std::uint8_t {
    Default,
    Luxembourg,
    Diekirch,
    Dikrech,
    Grevenmacher,
    Greiwemaacher,
    EschUelzecht,
    Iechternach,
    Kapellen,
    Klierf,
    Miersch,
    Reiden,
    Reimech,
    Veianen,
    Wolz,
};

enum class NorthMacedoniaSubregion : std::uint8_t {
    Default,
    Skopje,
    Eastern,
    Northeastern,
    Pelagonia,
    Polog,
    Southeastern,
    Southwestern,
    Vardar,
};

enum class MaltaSubregion : std::uint8_t {
    Default,
    Malta,
    PortRegion,
    GozoAndComino,
    GozoRegion,
    EasternRegion,
    NorthernRegion,
    SouthernRegion,
    WesternRegion,
};

enum class MontenegroSubregion : std::uint8_t {
    Default,
    Podgorica,
    Andrijevica,
    Bar,
    Berane,
    BijeloPolje,
    Budva,
    Cetinje,
    Danilovgrad,
    HercegNovi,
    Kolasin,
    Kotor,
    Mojkovac,
    Niksic,
    Plav,
    Pluzine,
    Pljevlja,
    Rozaje,
    Savnik,
    Tivat,
    Ulcinj,
    Zabljak,
};

enum class MozambiqueSubregion : std::uint8_t {
    Default,
    MaputoCity,
    MaputoProvince,
    CaboDelgado,
    Gaza,
    Inhambane,
    Manica,
    Nampula,
    Niassa,
    Sofala,
    Tete,
    Zambezia,
};

enum class NamibiaSubregion : std::uint8_t {
    Default,
    Khomas,
    Caprivi,
    Erongo,
    Hardap,
    Karas,
    Okavango,
    Kunene,
    Ohangwena,
    Omaheke,
    Omusati,
    Oshana,
    Oshikoto,
    Otjozondjupa,
};

enum class NetherlandsSubregion : std::uint8_t {
    Default,
    NorthHolland,
    Drenthe,
    Flevoland,
    Friesland,
    Fryslan,
    Gelderland,
    Groningen,
    Limburg,
    NorthBrabant,
    Overijssel,
    SouthHolland,
    Utrecht,
    Zeeland,
};

enum class NewZealandSubregion : std::uint8_t {
    Default,
    Wellington,
    Auckland,
    BayOfPlenty,
    Canterbury,
    Otago,
    HawkeSBay,
    ManawatuWanganui,
    Nelson,
    Northland,
    Rotorua,
    Southland,
    Taranaki,
    Waikato,
    CookIslands,
    Niue,
    Tokelau,
    RossDependency,
};

enum class NorwaySubregion : std::uint8_t {
    Default,
    Ostlandet,
    Oslo,
    NordNorge,
    Troms,
    Trondelag,
    Troondelage,
    Vestlandet,
    Vestland,
    Sorlandet,
    Agder,
    BearIsland,
    BouvetIsland,
    JanMayen,
    PeterIIsland,
    QueenMaudLand,
    Svalbard,
    Rogaland,
    MoreOgRomsdal,
    Nordland,
    Ostfold,
    Akershus,
    Buskerud,
    Innlandet,
    Vestfold,
    Telemark,
    Finnmark,
};

enum class PolandSubregion : std::uint8_t {
    Default,
    Masovia,
    LowerSilesia,
    KuyaviaPomerania,
    Lodz,
    Lublin,
    Lubusz,
    LesserPoland,
    Opole,
    Subcarpathia,
    Podlasie,
    Pomerania,
    Silesia,
    Swietokrzyskie,
    WarmiaMasuria,
    GreaterPoland,
    WesternPomerania,
};

enum class PortugalSubregion : std::uint8_t {
    Default,
    Lisbon,
    Alentejo,
    Evora,
    Algarve,
    Faro,
    Centro,
    Coimbra,
    Norte,
    Porto,
    Madeira,
    Azores,
    Acores,
    Aveiro,
    Beja,
    Braga,
    Braganca,
    CasteloBranco,
    Guarda,
    Leiria,
    Portalegre,
    Santarem,
    Setubal,
    VianaDoCastelo,
    VilaReal,
    Viseu,
};

enum class RomaniaSubregion : std::uint8_t {
    Default,
    Bucharest,
    Alba,
    Arad,
    Arges,
    Bacau,
    Bihor,
    BistritaNasaud,
    Botosani,
    Braila,
    Brasov,
    Buzau,
    Calarasi,
    CarasSeverin,
    Cluj,
    Constanta,
    Covasna,
    Dambovita,
    Dolj,
    Galati,
    Giurgiu,
    Gorj,
    Harghita,
    Hunedoara,
    Ialomita,
    Iasi,
    Ilfov,
    Maramures,
    Mehedinti,
    Mures,
    Neamt,
    Olt,
    Prahova,
    Salaj,
    SatuMare,
    Sibiu,
    Suceava,
    Teleorman,
    Timis,
    Tulcea,
    Valcea,
    Vaslui,
    Vrancea,
};

enum class RussiaSubregion : std::uint8_t {
    Default,
    CentralFederalDistrict,
    Moscow,
    FarEasternFederalDistrict,
    KhabarovskKrai,
    NorthwesternFederalDistrict,
    SaintPetersburg,
    SiberianFederalDistrict,
    NovosibirskOblast,
    SouthernFederalDistrict,
    RostovOblast,
    UralsFederalDistrict,
    SverdlovskOblast,
    VolgaFederalDistrict,
    NizhnyNovgorodOblast,
    Adygea,
    Bashkortostan,
    Buryatia,
    AltaiRepublic,
    Dagestan,
    Ingushetia,
    KabardinoBalkaria,
    Kalmykia,
    KarachayCherkessia,
    Karelia,
    KomiRepublic,
    MariEl,
    Mordovia,
    Sakha,
    NorthOssetia,
    Tatarstan,
    Tuva,
    Udmurtia,
    Khakassia,
    Chechnya,
    Chuvashia,
    AltaiKrai,
    KrasnodarKrai,
    KrasnoyarskKrai,
    PrimorskyKrai,
    StavropolKrai,
    AmurOblast,
    ArkhangelskOblast,
    AstrakhanOblast,
    BelgorodOblast,
    BryanskOblast,
    VladimirOblast,
    VolgogradOblast,
    VologdaOblast,
    VoronezhOblast,
    IvanovoOblast,
    IrkutskOblast,
    KaliningradOblast,
    KalugaOblast,
    KamchatkaKrai,
    KemerovoOblast,
    KirovOblast,
    KostromaOblast,
    KurganOblast,
    KurskOblast,
    LeningradOblast,
    LipetskOblast,
    MagadanOblast,
    MoscowOblast,
    MurmanskOblast,
    NovgorodOblast,
    OmskOblast,
    OrenburgOblast,
    OryolOblast,
    PenzaOblast,
    PermKrai,
    PskovOblast,
    RyazanOblast,
    SamaraOblast,
    SaratovOblast,
    SakhalinOblast,
    SmolenskOblast,
    TambovOblast,
    TverOblast,
    TomskOblast,
    TulaOblast,
    TyumenOblast,
    UlyanovskOblast,
    ChelyabinskOblast,
    ZabaykalskyKrai,
    YaroslavlOblast,
    JewishAutonomousOblast,
    NenetsAutonomousOkrug,
    KhantyMansiAutonomousOkrug,
    ChukotkaAutonomousOkrug,
    YamaloNenetsAutonomousOkrug,
};

enum class SerbiaSubregion : std::uint8_t {
    Default,
    CentralSerbia,
    Vojvodina,
    KosovoAndMetohija,
};

enum class SlovakiaSubregion : std::uint8_t {
    Default,
    Bratislava,
    BanskaBystrica,
    Kosice,
    Nitra,
    Presov,
    Trencin,
    Trnava,
    Zilina,
};

enum class SloveniaSubregion : std::uint8_t {
    Default,
    Carniola,
    LowerStyria,
    Prekmurje,
    SlovenianLittoral,
    Carinthia,
};

enum class SouthAfricaSubregion : std::uint8_t {
    Default,
    Gauteng,
    WesternCape,
    NorthernCape,
    EasternCape,
    KwaZuluNatal,
    FreeState,
    NorthWest,
    Mpumalanga,
    Limpopo,
};

enum class SpainSubregion : std::uint8_t {
    Default,
    Madrid,
    Andalusia,
    Aragon,
    PrincipalityOfAsturias,
    Asturias,
    BalearicIslands,
    CanaryIslands,
    Cantabria,
    CastileLaMancha,
    CastillaYLeon,
    CastileAndLeon,
    Catalonia,
    Valencia,
    ValenciaER13,
    Extremadura,
    Galicia,
    Murcia,
    Navarre,
    BasqueCountry,
    BasqueAutonomousCommunity,
    LaRioja,
    Ceuta,
    Melilla,
    Seville,
    Almeria,
    Cadiz,
    Cordoba,
    Granada,
    Huelva,
    Jaen,
    Malaga,
    Saragossa,
    Huesca,
    Teruel,
    Mallorca,
    Eivissa,
    Formentera,
    Menorca,
    Araba,
    Biscay,
    Gipuzkoa,
    GranCanaria,
    Tenerife,
    ElHierro,
    LaPalma,
    LaGomera,
    Fuerteventura,
    Lanzarote,
    Valladolid,
    Avila,
    Burgos,
    Leon,
    Palencia,
    Salamanca,
    Segovia,
    Soria,
    Zamora,
    Toledo,
    Albacete,
    CiudadReal,
    Cuenca,
    Guadalajara,
    Barcelona,
    AltPirineu,
    CampDeTarragona,
    CentralCatalonia,
    Girona,
    Ponent,
    Penedes,
    TerresDeLEbre,
    AranValley,
    Badajoz,
    Caceres,
    Coruna,
    Lugo,
    Ourense,
    Pontevedra,
    TuriaXuquerRegion,
    NorthernValencianCountry,
    InlandValencianCountry,
    CentralValencianCountry,
    SouthernValencianCountry,
};

enum class EswatiniSubregion : std::uint8_t {
    Default,
    Hhohho,
    Lubombo,
    Manzini,
    Shiselweni,
};

enum class SwedenSubregion : std::uint8_t {
    Default,
    StockholmCounty,
    SkaneCounty,
    VastraGotalandCounty,
    OstergotlandCounty,
    SodermanlandCounty,
    VarmlandCounty,
    UppsalaCounty,
    GavleborgCounty,
    VasterbottenCounty,
    NorrbottenCounty,
    GotlandIsland,
    JamtlandCounty,
    DalarnaCounty,
    BlekingeCounty,
    OrebroCounty,
    VasternorrlandCounty,
    JonkopingCounty,
    KronobergCounty,
    KalmarCounty,
    VastmanlandCounty,
    HallandCounty,
};

enum class SwitzerlandSubregion : std::uint8_t {
    Default,
    Bern,
    Appenzell,
    Aargau,
    BaselCity,
    Fribourg,
    Geneva,
    Glarus,
    Graubunden,
    Jura,
    Luzern,
    Neuchatel,
    Obwalden,
    StGallen,
    Schaffhausen,
    Schwyz,
    Solothurn,
    Thurgau,
    Ticino,
    Uri,
    Valais,
    Vaud,
    Zug,
    Zurich,
};

enum class TurkeySubregion : std::uint8_t {
    Default,
    Ankara,
    Istanbul,
    Izmir,
    Bursa,
    Adana,
    Gaziantep,
    Konya,
    Antalya,
    Diyarbakir,
    Mersin,
    Kayseri,
    Eskisehir,
    Sanliurfa,
    Malatya,
    Erzurum,
    Samsun,
    Van,
    Kahramanmaras,
    Denizli,
    Batman,
    Elazig,
    Sakarya,
    Kocaeli,
    Sivas,
    Manisa,
    Trabzon,
    Balikesir,
    Adiyaman,
    Tekirdag,
    Kirikkale,
    Osmaniye,
    Kutahya,
    Corum,
    Isparta,
    Aydin,
    Hatay,
    Mardin,
    Aksaray,
    Afyonkarahisar,
    Tokat,
    Edirne,
    Karaman,
    Ordu,
    Siirt,
    Erzincan,
    Cankiri,
    Zonguldak,
    Yozgat,
    Usak,
    NorthernCyprus,
};

enum class UnitedKingdomSubregion : std::uint8_t {
    Default,
    England,
    IsleOfMan,
    Scotland,
    Wales,
    NorthernIreland,
    GreaterLondon,
    London,
    EastMidlands,
    Nottinghamshire,
    EastOfEngland,
    Norfolk,
    NorthEast,
    TyneAndWear,
    NorthWest,
    Manchester,
    SouthEast,
    Hampshire,
    SouthWest,
    Bristol,
    WestMidlands,
    YorkshireAndTheHumber,
    WestYorkshire,
    AkrotiriAndDhekelia,
    Anguilla,
    BailiwickOfGuernsey,
    BailiwickOfJersey,
    Bermuda,
    BritishAntarcticTerritory,
    BritishIndianOceanTerritory,
    BritishVirginIslands,
    CaymanIslands,
    FalklandIslands,
    Gibraltar,
    Montserrat,
    PitcairnIslands,
    SaintHelenaAscensionAndTristanDaCunha,
    SouthGeorgiaAndTheSouthSandwichIslands,
    TurksAndCaicosIslands,
    Bedfordshire,
    Berkshire,
    Buckinghamshire,
    Cambridgeshire,
    Cheshire,
    Cornwall,
    Cumbria,
    Derbyshire,
    Devon,
    Dorset,
    Durham,
    Essex,
    Gloucestershire,
    Herefordshire,
    Hertfordshire,
    IsleOfWight,
    Kent,
    Lancashire,
    Leicestershire,
    Lincolnshire,
    Merseyside,
    Northamptonshire,
    Northumberland,
    Oxfordshire,
    Rutland,
    Shropshire,
    Somerset,
    Staffordshire,
    Suffolk,
    Surrey,
    EastSussex,
    WestSussex,
    Warwickshire,
    Wiltshire,
    Worcestershire,
    EastYorkshire,
    NorthYorkshire,
    SouthYorkshire,
    Edinburgh,
    Aberdeen,
    Aberdeenshire,
    Angus,
    ArgyllAndBute,
    Clackmannanshire,
    DumfriesAndGalloway,
    Dundee,
    EastAyrshire,
    EastDunbartonshire,
    EastLothian,
    EastRenfrewshire,
    Falkirk,
    Fife,
    Glasgow,
    Highland,
    Inverclyde,
    Midlothian,
    Moray,
    NaHEileananSiar,
    NorthAyrshire,
    NorthLanarkshire,
    Orkney,
    PerthAndKinross,
    Renfrewshire,
    ScottishBorders,
    Shetland,
    SouthAyrshire,
    SouthLanarkshire,
    Stirling,
    WestDunbartonshire,
    WestLothian,
    Cardiff,
    Anglesey,
    BlaenauGwent,
    Bridgend,
    Caerphilly,
    Carmarthenshire,
    Ceredigion,
    Conwy,
    Denbighshire,
    Flintshire,
    Gwynedd,
    MerthyrTydfil,
    Monmouthshire,
    NeathPortTalbot,
    Newport,
    Pembrokeshire,
    Powys,
    RhonddaCynonTaf,
    Swansea,
    Torfaen,
    ValeOfGlamorgan,
    Wrexham,
    Antrim,
    Armagh,
    Derry,
    Down,
    Fermanagh,
    Tyrone,
};

enum class ZambiaSubregion : std::uint8_t {
    Default,
    LusakaProvince,
    CentralProvince,
    CopperbeltProvince,
    EasternProvince,
    LuapulaProvince,
    NorthernProvince,
    NorthWesternProvince,
    SouthernProvince,
    WesternProvince,
};

enum class ZimbabweSubregion : std::uint8_t {
    Default,
    Harare,
    Bulawayo,
    Manicaland,
    MashonalandCentral,
    MashonalandEast,
    MashonalandWest,
    Masvingo,
    MatabelelandNorth,
    MatabelelandSouth,
    Midlands,
};

enum class AzerbaijanSubregion : std::uint8_t {
    Default,
    Absheron,
    Aran,
    GanjaQazakh,
    GubaKhachmaz,
    KalbajarLachin,
    Lankaran,
    MountainousShirvan,
    Nakhchivan,
    ShakiZaqatala,
    YukhariKarabakh,
};

enum class MauritaniaSubregion : std::uint8_t {
    Default,
    Nouakchott,
    AdrarRegion,
    AssabaRegion,
    BraknaRegion,
    DakhletNouadhibouRegion,
    GorgolRegion,
    GuidimakaRegion,
    HodhEchCharguiRegion,
    HodhElGharbiRegion,
    InchiriRegion,
    TagantRegion,
    TirisZemmourRegion,
    TrarzaRegion,
};

enum class MaliSubregion : std::uint8_t {
    Default,
    Bamako,
    GaoRegion,
    KayesRegion,
    KidalRegion,
    KoulikoroRegion,
    MenakaRegion,
    MoptiRegion,
    SegouRegion,
    SikassoRegion,
    TaoudenitRegion,
    TombouctouRegion,
};

enum class NigerSubregion : std::uint8_t {
    Default,
    Niamey,
    AgadezRegion,
    DiffaRegion,
    DossoRegion,
    MaradiRegion,
    TahouaRegion,
    TillaberiRegion,
    ZinderRegion,
};

enum class ChadSubregion : std::uint8_t {
    Default,
    NDjamena,
    BahrElGazel,
    Batha,
    Borkou,
    ChariBaguirmi,
    EnnediEst,
    EnnediOuest,
    Guera,
    HadjerLamis,
    Kanem,
    Lac,
    LogoneOccidental,
    LogoneOriental,
    Mandoul,
    MayoKebbiEst,
    MayoKebbiOuest,
    MoyenChari,
    Ouaddai,
    Salamat,
    Sila,
    Tandjile,
    Tibesti,
    WadiFira,
};

enum class SudanSubregion : std::uint8_t {
    Default,
    Khartoum,
    AlQadarif,
    BlueNile,
    CentralDarfur,
    EastDarfur,
    Gezira,
    Kassala,
    NorthDarfur,
    NorthKordofan,
    Northern,
    RedSea,
    RiverNile,
    Sennar,
    SouthDarfur,
    SouthKordofan,
    WestDarfur,
    WestKordofan,
    WhiteNile,
};

enum class EritreaSubregion : std::uint8_t {
    Default,
    CentralRegion,
    AnsebaRegion,
    GashBarkaRegion,
    NorthernRedSeaRegion,
    SouthernRedSeaRegion,
    SouthernRegion,
};

enum class DjiboutiSubregion : std::uint8_t {
    Default,
    DjiboutiRegion,
    AliSabiehRegion,
    ArtaRegion,
    DikhilRegion,
    ObockRegion,
    TadjourahRegion,
};

enum class SomaliaSubregion : std::uint8_t {
    Default,
    BanaadirRegion,
    AwdalRegion,
    BakoolRegion,
    BariRegion,
    BayRegion,
    GalguduudRegion,
    GedoRegion,
    HiranRegion,
    LowerJubaRegion,
    LowerShebelleRegion,
    MiddleJubaRegion,
    MiddleShebelleRegion,
    MudugRegion,
    NugalRegion,
    SanaagRegion,
    SoolRegion,
    TogdheerRegion,
    WoqooyiGalbeedRegion,
};

enum class AndorraSubregion : std::uint8_t {
    Default,
    AndorraLaVella,
    Canillo,
    Encamp,
    LaMassana,
    Ordino,
    SantJuliaDeLoria,
    EscaldesEngordany,
};

enum class TaiwanSubregion : std::uint8_t {
    Default,
    TaipeiCity,
    KaohsiungCity,
    KeelungCity,
    HsinchuCity,
    TaichungCity,
    ChiayiCity,
    TainanCity,
    TaipeiCounty,
    TaoyuanCounty,
    HsinChuCounty,
    MiaoliCounty,
    TaichungCounty,
    ChanghuaCounty,
    NantouCounty,
    YunlinCounty,
    ChiayiCounty,
    TainanCounty,
    KaohsiungCounty,
    PingtungCounty,
    YilanCounty,
    HualienCounty,
    TaitungCounty,
    PenghuCounty,
    KinmenCounty,
    LienchiangCounty,
};

enum class CambodiaSubregion : std::uint8_t {
    Default,
    PhnomPenh,
    BanteayMeanchey,
    Battambang,
    KampongCham,
    KampongChhnang,
    KampongSpeu,
    KampongThom,
    Kampot,
    Kandal,
    Kep,
    KohKong,
    Kratie,
    Mondulkiri,
    OddarMeanchey,
    Pailin,
    PreahSihanouk,
    PreahVihear,
    PreyVeng,
    Pursat,
    RatanakKiri,
    SiemReap,
    SteungTreng,
    SvayRieng,
    Takeo,
    TboungKhmum,
};

enum class LaosSubregion : std::uint8_t {
    Default,
    VientianePrefecture,
    Attapeu,
    Bokeo,
    Bolikhamsai,
    Champasak,
    HuaPhan,
    Khammouane,
    LuangNamtha,
    LuangPrabang,
    Oudomxay,
    Phongsali,
    Sayabouly,
    Salavan,
    Savannakhet,
    Sekong,
    VientianeProvince,
    XiengKhouang,
    XaisombounProvince,
};

enum class MongoliaSubregion : std::uint8_t {
    Default,
    Ulaanbaatar,
    ArkhangaiProvince,
    BayanOlgiiProvince,
    BayankhongorProvince,
    BulganProvince,
    DarkhanUulProvince,
    DornodProvince,
    DornogoviProvince,
    DundgoviProvince,
    GoviAltaiProvince,
    GovisumberProvince,
    KhentiiProvince,
    KhovdProvince,
    KhovsgolProvince,
    OmnogoviProvince,
    OrkhonProvince,
    OvorkhangaiProvince,
    SelengeProvince,
    SukhbaatarProvince,
    TovProvince,
    UvsProvince,
    ZavkhanProvince,
};

enum class MyanmarSubregion : std::uint8_t {
    Default,
    NaypyidawUnionTerritory,
    AyeyarwadyRegion,
    BagoRegion,
    ChinState,
    KachinState,
    KayahState,
    KayinState,
    MagwayRegion,
    MandalayRegion,
    MonState,
    RakhineState,
    SagaingRegion,
    ShanState,
    TanintharyiRegion,
    YangonRegion,
};

enum class NepalSubregion : std::uint8_t {
    Default,
    ProvinceNo3,
    Bagmati,
    ProvinceNo1,
    Koshi,
    ProvinceNo2,
    Madhesh,
    ProvinceNo5,
    Lumbini,
    GandakiPradesh,
    Gandaki,
    KarnaliPradesh,
    Karnali,
    SudurpashchimPradesh,
    Sudurpashchim,
};

enum class VietnamSubregion : std::uint8_t {
    Default,
    RedRiverDelta,
    CentralHighlands,
    MekongDelta,
    NorthCentralCoast,
    Northeast,
    Northwest,
    SouthCentralCoast,
    Southeast,
};

enum class NorthKoreaSubregion : std::uint8_t {
    Default,
    Pyongyang,
    PyongyangDirectlyGovernedCity,
    ChagangProvince,
    Chagang,
    KangwonProvince,
    NorthKangwon,
    NorthHamgyongProvince,
    NorthHamgyong,
    NorthHwanghaeProvince,
    NorthHwanghae,
    NorthPyonganProvince,
    NorthPyongan,
    Rason,
    RasonSpecialCity,
    RyanggangProvince,
    Ryanggang,
    SouthHamgyongProvince,
    SouthHamgyong,
    SouthHwanghaeProvince,
    SouthHwanghae,
    SouthPyonganProvince,
    SouthPyongan,
    KaesongSpecialCity,
    NampoSpecialCity,
};

enum class SouthKoreaSubregion : std::uint8_t {
    Default,
    SeoulTeukbyeolsi,
    Seoul,
    BusanGwangyeoksi,
    Busan,
    DaeguGwangyeoksi,
    Daegu,
    IncheonGwangyeoksi,
    Incheon,
    GwangjuGwangyeoksi,
    Gwangju,
    DaejeonGwangyeoksi,
    Daejeon,
    UlsanGwangyeoksi,
    Ulsan,
    GyeonggiDo,
    Gyeonggi,
    GangwonDo,
    SouthGangwon,
    ChungcheongbukDo,
    NorthChungcheong,
    ChungcheongnamDo,
    SouthChungcheong,
    JeollabukDo,
    NorthJeolla,
    JeollanamDo,
    SouthJeolla,
    GyeongsangbukDo,
    NorthGyeongsang,
    GyeongsangnamDo,
    SouthGyeongsang,
    JejuTeukbyeoljachido,
    Jeju,
    Sejong,
};

enum class BangladeshSubregion : std::uint8_t {
    Default,
    DhakaDivision,
    BarisalDivision,
    ChittagongDivision,
    KhulnaDivision,
    MymensinghDivision,
    RajshahiDivision,
    RangpurDivision,
    SylhetDivision,
};

enum class BhutanSubregion : std::uint8_t {
    Default,
    ThimphuDistrict,
    BumthangDistrict,
    ChukhaDistrict,
    DaganaDistrict,
    GasaDistrict,
    HaaDistrict,
    LhuntseDistrict,
    Mongar,
    Paro,
    PemagatshelDistrict,
    PunakhaDistrict,
    SamdrupJongkharDistrict,
    SamtseDistrict,
    SarpangDistrict,
    TrashigangDistrict,
    TrashiyangtseDistrict,
    TrongsaDistrict,
    TsirangDistrict,
    WangduePhodrangDistrict,
    ZhemgangDistrict,
};

enum class BruneiSubregion : std::uint8_t {
    Default,
    BruneiMuaraDistrict,
    BelaitDistrict,
    TemburongDistrict,
    TutongDistrict,
};

enum class MaldivesSubregion : std::uint8_t {
    Default,
    NorthCentral,
    Central,
    North,
    SouthCentral,
    South,
    UpperNorth,
    UpperSouth,
};

enum class SriLankaSubregion : std::uint8_t {
    Default,
    WesternProvince,
    CentralProvince,
    EasternProvince,
    NorthCentralProvince,
    NorthernProvince,
    NorthWesternProvince,
    SabaragamuwaProvince,
    SouthernProvince,
    UvaProvince,
};

enum class TimorLesteSubregion : std::uint8_t {
    Default,
    DiliMunicipality,
    AileuMunicipality,
    AinaroMunicipality,
    BaucauMunicipality,
    BobonaroMunicipality,
    CovaLimaMunicipality,
    ErmeraMunicipality,
    LautemMunicipality,
    LiquicaMunicipality,
    ManatutoMunicipality,
    ManufahiMunicipality,
    Oecusse,
    ViquequeMunicipality,
};

enum class HongKongSubregion : std::uint8_t {
    Default,
    NewTerritories,
    HongKongIsland,
    Kowloon,
};

enum class CookIslandsSubregion : std::uint8_t {
    Default,
    Southern,
    Northern,
};

enum class NorthernMarianaIslandsSubregion : std::uint8_t {
    Default,
    Saipan,
    NorthernIslandsMunicipality,
    Tinian,
    Rota,
};

enum class AmericanSamoaSubregion : std::uint8_t {
    Default,
    EasternDistrict,
    ManuADistrict,
    RoseAtoll,
    SwainsIsland,
    WesternDistrict,
};

enum class IndonesiaSubregion : std::uint8_t {
    Default,
    JakartaRaya,
    Aceh,
    Bali,
    Bengkulu,
    Jambi,
    CentralJava,
    EastJava,
    Papua,
    Yogyakarta,
    WestKalimantan,
    SouthKalimantan,
    KalimantanTengah,
    KalimantanTimur,
    Lampung,
    NusaTenggaraBarat,
    EastNusaTenggara,
    Riau,
    SulawesiSelatan,
    SulawesiTengah,
    SulawesiTenggara,
    WestSumatra,
    NorthSumatra,
    Maluku,
    MalukuUtara,
    JawaBarat,
    SulawesiUtara,
    SumateraSelatan,
    Banten,
    Gorontalo,
    KepulauanBangkaBelitung,
    IrianJayaBarat,
    KepulauanRiau,
    SulawesiBarat,
};

enum class ThailandSubregion : std::uint8_t {
    Default,
    KrungThepMahanakhon,
    MaeHongSon,
    ChiangMai,
    ChiangRai,
    Nan,
    Lamphun,
    Lampang,
    Phrae,
    Tak,
    Sukhothai,
    Uttaradit,
    KamphaengPhet,
    Phitsanulok,
    Phichit,
    Phetchabun,
    UthaiThani,
    NakhonSawan,
    NongKhai,
    Loei,
    SakonNakhon,
    KhonKaen,
    Kalasin,
    MahaSarakham,
    RoiEt,
    Chaiyaphum,
    NakhonRatchasima,
    Buriram,
    Surin,
    Sisaket,
    Narathiwat,
    ChaiNat,
    SingBuri,
    LopBuri,
    AngThong,
    PhraNakhonSiAyutthaya,
    SaraBuri,
    Nonthaburi,
    PathumThani,
    Phayao,
    SamutPrakan,
    NakhonNayok,
    Chachoengsao,
    ChonBuri,
    Rayong,
    Chanthaburi,
    Trat,
    Kanchanaburi,
    SuphanBuri,
    Ratchaburi,
    NakhonPathom,
    SamutSongkhram,
    SamutSakhon,
    Phetchaburi,
    PrachuapKhiriKhan,
    Chumphon,
    Ranong,
    SuratThani,
    Phangnga,
    Phuket,
    Krabi,
    NakhonSiThammarat,
    Trang,
    Phatthalung,
    Satun,
    Songkhla,
    Pattani,
    Yala,
    Yasothon,
    NakhonPhanom,
    PrachinBuri,
    UbonRatchathani,
    UdonThani,
    AmnatCharoen,
    Mukdahan,
    NongBuaLamphu,
    SaKaeo,
};

enum class PhilippinesSubregion : std::uint8_t {
    Default,
    Manila,
    AutonomousRegionInMuslimMindanao,
    Bicol,
    Cagayan,
    Calabarzon,
    Caraga,
    CentralLuzon,
    CentralVisayas,
    Cordillera,
    Davao,
    EasternVisayas,
    Ilocos,
    Mimaro,
    Mindanao,
    NorthernMindanao,
    Soccsksargen,
    WesternVisayas,
    ZamboangaPeninsula,
};

enum class MalaysiaSubregion : std::uint8_t {
    Default,
    KualaLumpur,
    Johor,
    Kedah,
    Kelantan,
    Melaka,
    NegeriSembilan,
    Pahang,
    Perak,
    Perlis,
    Penang,
    Sarawak,
    Selangor,
    Terengganu,
    Labuan,
    Sabah,
    Putrajaya,
};

enum class SaintBarthelemySubregion : std::uint8_t {
    Default,
    SousLeVentParish,
    AuVentParish,
};

enum class SaintPierreAndMiquelonSubregion : std::uint8_t {
    Default,
    SaintPierre,
    Miquelon,
};

enum class ChinaSubregion : std::uint8_t {
    Default,
    Beijing,
    Chongqing,
    Shanghai,
    Tianjin,
    Anhui,
    Fujian,
    Gansu,
    Guangdong,
    Guizhou,
    Hainan,
    Hebei,
    Heilongjiang,
    Henan,
    Hubei,
    HunanVanilla,
    Hunan,
    Jiangsu,
    Jiangxi,
    Jilin,
    Liaoning,
    Qinghai,
    Shannxi,
    Shandong,
    Shanxi,
    Sichuan,
    Yunnan,
    Zhejiang,
    Taiwan,
    GuangxiZhuangzu,
    Guangxi,
    NeiMenggu,
    InnerMongolia,
    NingxiaHuizu,
    Ningxia,
    XinjiangWeiwuErZu,
    Xinjiang,
    Xizang,
    Tibet,
};

enum class AfghanistanSubregion : std::uint8_t {
    Default,
    Kabul,
    Badakhshan,
    Badghis,
    Baghlan,
    Balkh,
    Bamyan,
    Daykundi,
    Farah,
    Faryab,
    Ghazni,
    Ghor,
    Helmand,
    Herat,
    Jowzjan,
    Kandahar,
    Kapisa,
    Khost,
    Kunar,
    Kunduz,
    Laghman,
    Logar,
    Nangarhar,
    Nimruz,
    Nuristan,
    Paktia,
    Paktika,
    Panjshir,
    Parwan,
    Samangan,
    SarEPol,
    Takhar,
    Urozgan,
    Wardak,
    Zabul,
};

enum class KazakhstanSubregion : std::uint8_t {
    Default,
    NurSultan,
    AkmolaRegion,
    AktobeRegion,
    Almaty,
    AlmatyRegion,
    AtyrauRegion,
    Baikonur,
    EastKazakhstanRegion,
    JambylRegion,
    KaragandaRegion,
    KostanayRegion,
    KyzylordaRegion,
    MagystauRegion,
    NorthKazakhstanRegion,
    PavlodarRegion,
    Shymkent,
    TurkistanRegion,
    WestKazakhstanRegion,
};

enum class KyrgyzstanSubregion : std::uint8_t {
    Default,
    ChuyRegion,
    BatkenRegion,
    IssykKulRegion,
    JalalAbadRegion,
    NarynRegion,
    OshRegion,
    TalasRegion,
};

enum class PakistanSubregion : std::uint8_t {
    Default,
    IslamabadCapitalTerritory,
    AzadJammuAndKashmir,
    Balochistan,
    GilgitBaltistan,
    KhyberPakhtunkhwa,
    Punjab,
    Sindh,
};

enum class TajikistanSubregion : std::uint8_t {
    Default,
    DistrictsOfRepublicanSubordination,
    GornoBadakhshanAutonomousRegion,
    KhatlonRegion,
    SughdRegion,
};

enum class TurkmenistanSubregion : std::uint8_t {
    Default,
    Ashgabat,
    AhalRegion,
    BalkanRegion,
    DashoguzRegion,
    LebapRegion,
    MaryRegion,
};

enum class UzbekistanSubregion : std::uint8_t {
    Default,
    TashkentRegion,
    AndijanRegion,
    BukharaRegion,
    FerganaRegion,
    JizzakhRegion,
    Karakalpakstan,
    NamanganRegion,
    NavoiyRegion,
    QashqadaryoRegion,
    SamarqandRegion,
    SirdaryoRegion,
    SurxondaryoRegion,
    XorazmRegion,
};

enum class UAESubregion : std::uint8_t {
    Default,
    AbuDhabi,
    Ajman,
    AshShariqah,
    RasAlKhaimah,
    Dubai,
    AlFujayrah,
    UmmAlQaywayn,
};

enum class IndiaSubregion : std::uint8_t {
    Default,
    Delhi,
    AndamanAndNicobarIslands,
    AndhraPradesh,
    Assam,
    Chandigarh,
    DadraAndNagarHaveli,
    Gujarat,
    Haryana,
    HimachalPradesh,
    Kerala,
    Lakshadweep,
    Maharashtra,
    Manipur,
    Meghalaya,
    Karnataka,
    Nagaland,
    Odisha,
    Puducherry,
    Punjab,
    Rajasthan,
    TamilNadu,
    Tripura,
    WestBengal,
    Sikkim,
    Mizoram,
    DamanAndDiu,
    Goa,
    Bihar,
    MadhyaPradesh,
    UttarPradesh,
    Chhattisgarh,
    Jharkhand,
    Uttarakhand,
    Other,
};

enum class EgyptSubregion : std::uint8_t {
    Default,
    AlQahirah,
    AdDaqahliyah,
    AlBahrAlAhmar,
    AlBuhayrah,
    AlFayyum,
    AlGharbiyah,
    AlIskandariyah,
    AlIsmaIliyah,
    AlJizah,
    AlMinufiyah,
    AlMinya,
    AlQalyubiyah,
    AlWadiAlJadid,
    AshSharqiyah,
    AsSuways,
    Aswan,
    Asyut,
    BaniSuwayf,
    BurSaId,
    Dumyat,
    KafrAshShaykh,
    Matruh,
    Qina,
    Suhaj,
    JanubSina,
    ShamalSina,
    Luxor,
};

enum class OmanSubregion : std::uint8_t {
    Default,
    Masqat,
    AdDakhiliyah,
    AlBatinah,
    AlWusta,
    AshSharqiyah,
    AzZahirah,
    Musandam,
    Zufar,
};

enum class QatarSubregion : std::uint8_t {
    Default,
    AdDawhah,
    AlDaayen,
    AlKhor,
    AlRayyan,
    AlShamal,
    AlWakrah,
    AlShahaniya,
    UmmSalal,
};

enum class KuwaitSubregion : std::uint8_t {
    Default,
    AlAsimahGovernorate,
    AhmadiGovernorate,
    FarwaniyaGovernorate,
    HawalliGovernorate,
    JahraGovernorate,
    MubarakAlKabeerGovernorate,
};

enum class SaudiArabiaSubregion : std::uint8_t {
    Default,
    ArRiyad,
    AlBahah,
    AlMadinah,
    AshSharqiyah,
    AlQasim,
    Asir,
    HaIl,
    Makkah,
    AlHududAshShamaliyah,
    Najran,
    Jizan,
    Tabuk,
    AlJawf,
};

enum class SyriaSubregion : std::uint8_t {
    Default,
    Damascus,
    AlHasakah,
    AlLadhiqiyah,
    AlQunaytirah,
    ArRaqqah,
    AsSuwayda,
    DarA,
    DayrAzZawr,
    RifDimashq,
    Halab,
    Hamah,
    Hims,
    Idlib,
    Tartus,
};

enum class BahrainSubregion : std::uint8_t {
    Default,
    CapitalGovernorate,
    MuharraqGovernorate,
    NorthernGovernorate,
    SouthernGovernorate,
};

enum class JordanSubregion : std::uint8_t {
    Default,
    AmmanGovernorate,
    AjlounGovernorate,
    AqabaGovernorate,
    BalqaGovernorate,
    IrbidGovernorate,
    JerashGovernorate,
    KarakGovernorate,
    MaAnGovernorate,
    MadabaGovernorate,
    MafraqGovernorate,
    TafilahGovernorate,
    ZarqaGovernorate,
};

enum class IranSubregion : std::uint8_t {
    Default,
    Region1,
    Region2,
    Region3,
    Region4,
    Region5,
};

enum class IraqSubregion : std::uint8_t {
    Default,
    BaghdadGovernorate,
    AlAnbarGovernorate,
    AlQadisiyyahGovernorate,
    BabilGovernorate,
    BasraGovernorate,
    DhiQarGovernorate,
    DiyalaGovernorate,
    DohukGovernorate,
    ErbilGovernorate,
    HalabjaGovernorate,
    KarbalaGovernorate,
    KirkukGovernorate,
    MaysanGovernorate,
    MuthannaGovernorate,
    NajafGovernorate,
    NinevehGovernorate,
    SaladinGovernorate,
    SulaymaniyahGovernorate,
    WasitGovernorate,
};

enum class IsraelSubregion : std::uint8_t {
    Default,
    JerusalemDistrict,
    CentralDistrict,
    HaifaDistrict,
    JudeaAndSamariaArea,
    NorthernDistrict,
    SouthernDistrict,
    TelAvivDistrict,
};

enum class LebanonSubregion : std::uint8_t {
    Default,
    BeirutGovernorate,
    AkkarGovernorate,
    BaalbekHermelGovernorate,
    BeqaaGovernorate,
    MountLebanonGovernorate,
    NabatiehGovernorate,
    NorthGovernorate,
    SouthGovernorate,
};

enum class PalestineSubregion : std::uint8_t {
    Default,
    WestBank,
    RamallahAndAlBireh,
    GazaStrip,
    Gaza,
    Jerusalem,
    Bethlehem,
    DeirAlBalah,
    Hebron,
    Jenin,
    Jericho,
    KhanYunis,
    Nablus,
    NorthGaza,
    Qalqilya,
    Rafah,
    Salfit,
    Tubas,
    Tulkarm,
};

enum class YemenSubregion : std::uint8_t {
    Default,
    SanaaGovernorate,
    AmranGovernorate,
    AbyanGovernorate,
    AdenGovernorate,
    AlBaydaGovernorate,
    AlHudaydahGovernorate,
    AlJawfGovernorate,
    AlMahrahGovernorate,
    AlMahwitGovernorate,
    DhaleGovernorate,
    DhamarGovernorate,
    HadhramautGovernorate,
    HajjahGovernorate,
    IbbGovernorate,
    LahijGovernorate,
    MaRibGovernorate,
    RaymahGovernorate,
    SaadaGovernorate,
    ShabwahGovernorate,
    SocotraGovernorate,
    TaizGovernorate,
};

enum class FrenchPolynesiaSubregion : std::uint8_t {
    Default,
    WindwardIslands,
    AustralIslands,
    LeewardIslands,
    MarquesasIslands,
    TuamotuGambier,
};

enum class NewCaledoniaSubregion : std::uint8_t {
    Default,
    SouthProvince,
    LoyaltyIslandsProvince,
    NorthProvince,
};

enum class WallisAndFutunaSubregion : std::uint8_t {
    Default,
    Uvea,
    Alo,
    Sigave,
};

enum class NigeriaSubregion : std::uint8_t {
    Default,
    FederalCapitalTerritory,
    Abia,
    Adamawa,
    AkwaIbom,
    Anambra,
    Bauchi,
    Bayelsa,
    Benue,
    Borno,
    CrossRiver,
    Delta,
    Ebonyi,
    Enugu,
    Edo,
    Ekiti,
    Gombe,
    Imo,
    Jigawa,
    Kaduna,
    Kano,
    Katsina,
    Kebbi,
    Kogi,
    Kwara,
    Lagos,
    Nasarawa,
    Niger,
    Ogun,
    Ondo,
    Osun,
    Oyo,
    Plateau,
    Rivers,
    Sokoto,
    Taraba,
    Yobe,
    Zamfara,
};

enum class AngolaSubregion : std::uint8_t {
    Default,
    Luanda,
    Bengo,
    Benguela,
    Bie,
    Cabinda,
    CuandoCubango,
    CuanzaNorte,
    CuanzaSul,
    Cunene,
    Huambo,
    Huila,
    LundaNorte,
    LundaSul,
    Malanje,
    Moxico,
    Namibe,
    Uige,
    Zaire,
};

enum class GhanaSubregion : std::uint8_t {
    Default,
    GreaterAccra,
    Ashanti,
    BrongAhafo,
    Central,
    Eastern,
    Northern,
    UpperEast,
    UpperWest,
    Volta,
    Western,
};

enum class TogoSubregion : std::uint8_t {
    Default,
    Maritime,
    Centrale,
    Kara,
    Plateaux,
    Savanes,
};

enum class BeninSubregion : std::uint8_t {
    Default,
    Oueme,
    Alibori,
    Atakora,
    Atlantique,
    Borgou,
    Collines,
    Donga,
    Kouffo,
    Littoral,
    Mono,
    Plateau,
    Zou,
};

enum class BurkinaFasoSubregion : std::uint8_t {
    Default,
    Centre,
    BoucleDuMouhoun,
    Cascades,
    CentreEst,
    CentreNord,
    CentreOuest,
    CentreSud,
    Est,
    HautsBassins,
    Nord,
    PlateauCentral,
    Sahel,
    SudOuest,
};

enum class IvoryCoastSubregion : std::uint8_t {
    Default,
    Yamoussoukro,
    Abidjan,
    BasSassandra,
    Comoe,
    Denguele,
    GohDjiboua,
    Lacs,
    Lagunes,
    Montagnes,
    SassandraMarahoue,
    Savanes,
    ValleeDuBandama,
    Woroba,
    Zanzan,
};

enum class LiberiaSubregion : std::uint8_t {
    Default,
    Montserrado,
    Bomi,
    Bong,
    Gbarpolu,
    GrandBassa,
    GrandCapeMount,
    GrandGedeh,
    GrandKru,
    Lofa,
    Margibi,
    Maryland,
    Nimba,
    Rivercess,
    RiverGee,
    Sinoe,
};

enum class SierraLeoneSubregion : std::uint8_t {
    Default,
    WesternArea,
    EasternProvince,
    NorthernProvince,
    NorthWestProvince,
    SouthernProvince,
};

enum class GuineaSubregion : std::uint8_t {
    Default,
    Conakry,
    Boke,
    Faranah,
    Kankan,
    Kindia,
    Labe,
    Mamou,
    Nzerekore,
};

enum class GuineaBissauSubregion : std::uint8_t {
    Default,
    Bissau,
    East,
    North,
    South,
};

enum class SenegalSubregion : std::uint8_t {
    Default,
    Dakar,
    Diourbel,
    Fatick,
    Kaffrine,
    Kaolack,
    Kedougou,
    Kolda,
    Louga,
    Matam,
    SaintLouis,
    Sedhiou,
    Tambacounda,
    Thies,
    Ziguinchor,
};

enum class TheGambiaSubregion : std::uint8_t {
    Default,
    Banjul,
    CentralRiver,
    LowerRiver,
    NorthBank,
    UpperRiver,
    Western,
};

enum class CapeVerdeSubregion : std::uint8_t {
    Default,
    Santiago,
    BoaVista,
    Brava,
    Fogo,
    Maio,
    Sal,
    SantoAntao,
    SaoNicolau,
    SaoVicente,
};

enum class SaintHelenaAscensionAndTristanDaCunhaSubregion : std::uint8_t {
    Default,
    SaintHelena,
    AscensionIsland,
    TristanDaCunha,
};

enum class MoldovaSubregion : std::uint8_t {
    Default,
    Chisinau,
    AneniiNoiDistrict,
    Balti,
    BasarabeascaDistrict,
    Bender,
    BriceniDistrict,
    CahulDistrict,
    CalarasiDistrict,
    CantemirDistrict,
    CauseniDistrict,
    CimisliaDistrict,
    CriuleniDistrict,
    DonduseniDistrict,
    DrochiaDistrict,
    DubasariDistrict,
    EdinetDistrict,
    FalestiDistrict,
    FlorestiDistrict,
    Gagauzia,
    GlodeniDistrict,
    HincestiDistrict,
    IaloveniDistrict,
    LeovaDistrict,
    NisporeniDistrict,
    OcnitaDistrict,
    OrheiDistrict,
    RezinaDistrict,
    RiscaniDistrict,
    SingereiDistrict,
    SoldanestiDistrict,
    SorocaDistrict,
    StefanVodaDistrict,
    StraseniDistrict,
    TaracliaDistrict,
    TelenestiDistrict,
    Transnistria,
    UngheniDistrict,
};

enum class UkraineSubregion : std::uint8_t {
    Default,
    KievOblast,
    KyivOblast,
    AutonomousRepublicOfCrimea,
    CherkasyOblast,
    ChernihivOblast,
    ChernivtsiOblast,
    DnipropetrovskOblast,
    DonetskOblast,
    IvanoFrankivskOblast,
    KharkivOblast,
    KhersonOblast,
    KhmelnytskyiOblast,
    KirovohradOblast,
    LuhanskOblast,
    LvivOblast,
    MykolaivOblast,
    OdessaOblast,
    PoltavaOblast,
    RivneOblast,
    Sevastopol,
    SumyOblast,
    TernopilOblast,
    VinnytsiaOblast,
    VolynOblast,
    ZakarpattiaOblast,
    ZaporizhiaOblast,
    ZhytomyrOblast,
};

enum class CameroonSubregion : std::uint8_t {
    Default,
    CentralCameroon,
    Adamawa,
    EastCameroon,
    FarNorthCameroon,
    LittoralCameroon,
    NorthCameroon,
    NorthwestCameroon,
    SouthCameroon,
    SouthwestCameroon,
    WestCameroon,
};

enum class CentralAfricanRepublicSubregion : std::uint8_t {
    Default,
    Bangui,
    BaminguiBangoran,
    BasseKotto,
    HautMbomou,
    HauteKotto,
    Kemo,
    Lobaye,
    MambereKadei,
    Mbomou,
    NanaGrebizi,
    NanaMambere,
    OmbellaMPoko,
    Ouaka,
    Ouham,
    OuhamPende,
    SanghaMbaere,
    Vakaga,
};

enum class DemocraticRepublicOfTheCongoSubregion : std::uint8_t {
    Default,
    Kinshasa,
    BasUele,
    Equateur,
    HautKatangaProvince,
    HautLomami,
    HautUele,
    IturiProvince,
    KasaiCentral,
    KasaiOriental,
    KasaiProvince,
    KongoCentral,
    Kwango,
    KwiluProvince,
    LomamiProvince,
    LualabaProvince,
    MaiNdombeProvince,
    Maniema,
    Mongala,
    NordUbangi,
    NorthKivu,
    Sankuru,
    SouthKivu,
    SudUbangi,
    TanganyikaProvince,
    Tshopo,
    Tshuapa,
};

enum class RepublicOfTheCongoSubregion : std::uint8_t {
    Default,
    Brazzaville,
    Bouenza,
    Cuvette,
    CuvetteOuest,
    Kouilou,
    Lekoumou,
    Likouala,
    Niari,
    Plateaux,
    PointeNoire,
    Pool,
    Sangha,
};

enum class EquatorialGuineaSubregion : std::uint8_t {
    Default,
    InsularRegion,
    ContinentalRegion,
};

enum class GabonSubregion : std::uint8_t {
    Default,
    Estuaire,
    HautOgooue,
    MoyenOgooue,
    Ngounie,
    Nyanga,
    OgooueIvindo,
    OgooueLolo,
    OgooueMaritime,
    WoleuNtem,
};

enum class SaoTomeAndPrincipeSubregion : std::uint8_t {
    Default,
    SaoTome,
    Principe,
};

enum class AlgeriaSubregion : std::uint8_t {
    Default,
    AlgiersProvince,
    AdrarProvince,
    AinDeflaProvince,
    AinTemouchentProvince,
    AnnabaProvince,
    BatnaProvince,
    BecharProvince,
    BejaiaProvince,
    BiskraProvince,
    BlidaProvince,
    BordjBouArreridjProvince,
    BouiraProvince,
    BoumerdesProvince,
    ChlefProvince,
    ConstantineProvince,
    DjelfaProvince,
    ElBayadhProvince,
    ElOuedProvince,
    ElTarefProvince,
    GhardaiaProvince,
    GuelmaProvince,
    IlliziProvince,
    JijelProvince,
    KhenchelaProvince,
    LaghouatProvince,
    MSilaProvince,
    MascaraProvince,
    MedeaProvince,
    MilaProvince,
    MostaganemProvince,
    NaamaProvince,
    OranProvince,
    OuarglaProvince,
    OumElBouaghiProvince,
    RelizaneProvince,
    SaidaProvince,
    SetifProvince,
    SidiBelAbbesProvince,
    SkikdaProvince,
    SoukAhrasProvince,
    TamanrassetProvince,
    TebessaProvince,
    TiaretProvince,
    TindoufProvince,
    TipazaProvince,
    TissemsiltProvince,
    TiziOuzouProvince,
    TlemcenProvince,
};

enum class EthiopiaSubregion : std::uint8_t {
    Default,
    OromiaRegion,
    AfarRegion,
    AmharaRegion,
    BenishangulGumuzRegion,
    DireDawa,
    GambelaRegion,
    HarariRegion,
    SomaliRegion,
    SouthernNationsNationalitiesAndPeoplesRegion,
    TigrayRegion,
};

enum class LibyaSubregion : std::uint8_t {
    Default,
    Tripolitania,
    TripoliDistrict,
    Cyrenaica,
    ButnanDistrict,
    Fezzan,
    DernaDistrict,
    JabalAlAkhdar,
    MarjDistrict,
    BenghaziDistrict,
    AlWahatDistrict,
    KufraDistrict,
    SirteDistrict,
    MisrataDistrict,
    MurqubDistrict,
    JafaraDistrict,
    ZawiyaDistrict,
    NuqatAlKhamsDistrict,
    JabalAlGharbiDistrict,
    NalutDistrict,
    JufraDistrict,
    WadiAlShatiiDistrict,
    SabhaDistrict,
    WadiAlHayaaDistrict,
    GhatDistrict,
    MurzuqDistrict,
};

enum class MoroccoSubregion : std::uint8_t {
    Default,
    RabatSaleKenitra,
    BeniMellalKhenifra,
    CasablancaSettat,
    DakhlaOuedEdDahab,
    DraaTafilalet,
    FesMeknes,
    GuelmimOuedNoun,
    LaayouneSakiaElHamra,
    MarrakeshSafi,
    Oriental,
    SoussMassa,
    TangerTetouanAlHoceima,
};

enum class SouthSudanSubregion : std::uint8_t {
    Default,
    Equatoria,
    BahrElGhazal,
    GreaterUpperNile,
};

enum class TunisiaSubregion : std::uint8_t {
    Default,
    TunisGovernorate,
    ArianaGovernorate,
    BejaGovernorate,
    BenArousGovernorate,
    BizerteGovernorate,
    GabesGovernorate,
    GafsaGovernorate,
    JendoubaGovernorate,
    KairouanGovernorate,
    KasserineGovernorate,
    KebiliGovernorate,
    KefGovernorate,
    MahdiaGovernorate,
    ManoubaGovernorate,
    MedenineGovernorate,
    MonastirGovernorate,
    NabeulGovernorate,
    SfaxGovernorate,
    SidiBouzidGovernorate,
    SilianaGovernorate,
    SousseGovernorate,
    TataouineGovernorate,
    TozeurGovernorate,
    ZaghouanGovernorate,
};

enum class SahrawiArabDemocraticRepublicSubregion : std::uint8_t {
    Default,
    Tifariti,
    ElAaiun,
    Agounit,
    Auserd,
    BirLehlou,
    Dajla,
    BirTiguisit,
    Esmara,
    Dougaj,
    Meharrize,
    Mijek,
    SouthernProvinces,
    Zug,
};

enum class SomalilandSubregion : std::uint8_t {
    Default,
    WoqooyiGalbeed,
    Awdal,
    Sahil,
    Sanaag,
    Sool,
    Togdheer,
};

enum class CubaSubregion : std::uint8_t {
    Default,
    LaHabana,
    Artemisa,
    Granma,
    Camaguey,
    CiegoDeAvila,
    Cienfuegos,
    Guantanamo,
    Holguin,
    LasTunas,
    Matanzas,
    IslaDeLaJuventud,
    PinarDelRio,
    Mayabeque,
    SanctiSpiritus,
    VillaClara,
    SantiagoDeCuba,
};

enum class BurundiSubregion : std::uint8_t {
    Default,
    Eastern,
    Northern,
    Southern,
    Western,
};

enum class ComorosSubregion : std::uint8_t {
    Default,
    GrandeComore,
    Anjouan,
    Moheli,
};

enum class KenyaSubregion : std::uint8_t {
    Default,
    Nairobi,
    Central,
    Coast,
    Eastern,
    NorthEastern,
    Nyanza,
    RiftValley,
    Western,
};

enum class MadagascarSubregion : std::uint8_t {
    Default,
    Analamanga,
    AlaotraMangoro,
    AmoronIMania,
    Analanjirofo,
    Androy,
    Anosy,
    AtsimoAndrefana,
    AtsimoAtsinanana,
    Atsinanana,
    Betsiboka,
    Boeny,
    Bongolava,
    Diana,
    HauteMatsiatra,
    Ihorombe,
    Itasy,
    Melaky,
    Menabe,
    Sava,
    Sofia,
    Vakinankaratra,
    VatovavyFitovinany,
};

enum class MalawiSubregion : std::uint8_t {
    Default,
    CentralRegion,
    NorthernRegion,
    SouthernRegion,
};

enum class RwandaSubregion : std::uint8_t {
    Default,
    KigaliProvince,
    EasternProvince,
    NorthernProvince,
    SouthernProvince,
    WesternProvince,
};

enum class TanzaniaSubregion : std::uint8_t {
    Default,
    DodomaRegion,
    ArushaRegion,
    DarEsSalaamRegion,
    GeitaRegion,
    IringaRegion,
    KageraRegion,
    KataviRegion,
    KigomaRegion,
    KilimanjaroRegion,
    LindiRegion,
    ManyaraRegion,
    MaraRegion,
    MbeyaRegion,
    MjiniMagharibiRegion,
    MorogoroRegion,
    MtwaraRegion,
    MwanzaRegion,
    NjombeRegion,
    PembaNorthRegion,
    PembaSouthRegion,
    PwaniRegion,
    RukwaRegion,
    RuvumaRegion,
    ShinyangaRegion,
    SimiyuRegion,
    SingidaRegion,
    SongweRegion,
    TaboraRegion,
    TangaRegion,
    UngujaNorthRegion,
    UngujaSouthRegion,
};

enum class UgandaSubregion : std::uint8_t {
    Default,
    Central,
    Eastern,
    Northern,
    Western,
};

enum class FrenchSouthernAndAntarcticLandsSubregion : std::uint8_t {
    Default,
    ScatteredIslandsInTheIndianOcean,
    AdelieLand,
    CrozetIslands,
    IleSaintPaulIleAmsterdam,
    KerguelenIslands,
};

enum class BritishAntarcticTerritorySubregion : std::uint8_t {
    Default,
    AdelaideIsland,
    AlexanderIsland,
    BruntIceShelf,
    EllsworthLand,
    GrahamLand,
    QueenElizabethLand,
    SignyIsland,
    SouthOrkneyIslands,
    SouthShetlandIslands,
};

enum class FederatedStatesOfMicronesiaSubregion : std::uint8_t {
    Default,
    Pohnpei,
    Chuuk,
    Kosrae,
    Yap,
};

enum class FijiSubregion : std::uint8_t {
    Default,
    CentralDivision,
    EasternDivision,
    NorthernDivision,
    WesternDivision,
};

enum class KiribatiSubregion : std::uint8_t {
    Default,
    GilbertIslands,
    LineIslands,
    PhoenixIslands,
};

enum class MarshallIslandsSubregion : std::uint8_t {
    Default,
    RatakChain,
    RalikChain,
};

enum class PalauSubregion : std::uint8_t {
    Default,
    Melekeok,
    Aimeliik,
    Airai,
    Angaur,
    Hatohobei,
    Kayangel,
    Koror,
    Ngaraard,
    Ngarchelong,
    Ngardmau,
    Ngatpang,
    Ngchesar,
    Ngeremlengui,
    Ngiwal,
    Peleliu,
    Sonsorol,
};

enum class PapuaNewGuineaSubregion : std::uint8_t {
    Default,
    SouthernRegion,
    HighlandsRegion,
    IslandsRegion,
    MomaseRegion,
};

enum class SamoaSubregion : std::uint8_t {
    Default,
    Upolu,
    SavaiI,
};

enum class SolomonIslandsSubregion : std::uint8_t {
    Default,
    GuadalcanalProvince,
    CentralProvince,
    ChoiseulProvince,
    IsabelProvince,
    MakiraUlawaProvince,
    MalaitaProvince,
    RennellAndBellonaProvince,
    TemotuProvince,
    WesternProvince,
};

enum class TokelauSubregion : std::uint8_t {
    Default,
    Atafu,
    Fakaofo,
    Nukunonu,
};

enum class TongaSubregion : std::uint8_t {
    Default,
    Tongatapu,
    Eua,
    HaApai,
    OngoNiua,
    VavaU,
};

enum class TuvaluSubregion : std::uint8_t {
    Default,
    Funafuti,
    Nanumanga,
    Nanumea,
    Niulakita,
    Niutao,
    Nui,
    Nukufetau,
    Nukulaelae,
    Vaitupu,
};

enum class VanuatuSubregion : std::uint8_t {
    Default,
    Shefa,
    Malampa,
    Penama,
    Sanma,
    Tafea,
    Torba,
};

enum class CocosKeelingIslandsSubregion : std::uint8_t {
    Default,
    WestIsland,
    HomeIsland,
};

enum class GreenlandSubregion : std::uint8_t {
    Default,
    Semersooq,
    Avannaata,
    Kujalleq,
    Qeqertalik,
    Qeqqata,
};

/// @brief Maps each per-country subregion enum to the country it belongs to.
template <typename T>
struct SubregionTraits;

template <>
struct SubregionTraits<JapanSubregion> {
    static constexpr Country kCountry{Country::Japan};
};

template <>
struct SubregionTraits<AntarcticaSubregion> {
    static constexpr Country kCountry{Country::Antarctica};
};

template <>
struct SubregionTraits<CaribbeanNetherlandsSubregion> {
    static constexpr Country kCountry{Country::CaribbeanNetherlands};
};

template <>
struct SubregionTraits<FalklandIslandsSubregion> {
    static constexpr Country kCountry{Country::FalklandIslands};
};

template <>
struct SubregionTraits<ScotlandSubregion> {
    static constexpr Country kCountry{Country::Scotland};
};

template <>
struct SubregionTraits<WalesSubregion> {
    static constexpr Country kCountry{Country::Wales};
};

template <>
struct SubregionTraits<AntiguaAndBarbudaSubregion> {
    static constexpr Country kCountry{Country::AntiguaAndBarbuda};
};

template <>
struct SubregionTraits<ArgentinaSubregion> {
    static constexpr Country kCountry{Country::Argentina};
};

template <>
struct SubregionTraits<BelizeSubregion> {
    static constexpr Country kCountry{Country::Belize};
};

template <>
struct SubregionTraits<BoliviaSubregion> {
    static constexpr Country kCountry{Country::Bolivia};
};

template <>
struct SubregionTraits<BrazilSubregion> {
    static constexpr Country kCountry{Country::Brazil};
};

template <>
struct SubregionTraits<BritishVirginIslandsSubregion> {
    static constexpr Country kCountry{Country::BritishVirginIslands};
};

template <>
struct SubregionTraits<CanadaSubregion> {
    static constexpr Country kCountry{Country::Canada};
};

template <>
struct SubregionTraits<CaymanIslandsSubregion> {
    static constexpr Country kCountry{Country::CaymanIslands};
};

template <>
struct SubregionTraits<ChileSubregion> {
    static constexpr Country kCountry{Country::Chile};
};

template <>
struct SubregionTraits<ColombiaSubregion> {
    static constexpr Country kCountry{Country::Colombia};
};

template <>
struct SubregionTraits<CostaRicaSubregion> {
    static constexpr Country kCountry{Country::CostaRica};
};

template <>
struct SubregionTraits<DominicanRepublicSubregion> {
    static constexpr Country kCountry{Country::DominicanRepublic};
};

template <>
struct SubregionTraits<EcuadorSubregion> {
    static constexpr Country kCountry{Country::Ecuador};
};

template <>
struct SubregionTraits<ElSalvadorSubregion> {
    static constexpr Country kCountry{Country::ElSalvador};
};

template <>
struct SubregionTraits<FrenchGuianaSubregion> {
    static constexpr Country kCountry{Country::FrenchGuiana};
};

template <>
struct SubregionTraits<GuatemalaSubregion> {
    static constexpr Country kCountry{Country::Guatemala};
};

template <>
struct SubregionTraits<GuyanaSubregion> {
    static constexpr Country kCountry{Country::Guyana};
};

template <>
struct SubregionTraits<HaitiSubregion> {
    static constexpr Country kCountry{Country::Haiti};
};

template <>
struct SubregionTraits<HondurasSubregion> {
    static constexpr Country kCountry{Country::Honduras};
};

template <>
struct SubregionTraits<JamaicaSubregion> {
    static constexpr Country kCountry{Country::Jamaica};
};

template <>
struct SubregionTraits<MexicoSubregion> {
    static constexpr Country kCountry{Country::Mexico};
};

template <>
struct SubregionTraits<NicaraguaSubregion> {
    static constexpr Country kCountry{Country::Nicaragua};
};

template <>
struct SubregionTraits<PanamaSubregion> {
    static constexpr Country kCountry{Country::Panama};
};

template <>
struct SubregionTraits<ParaguaySubregion> {
    static constexpr Country kCountry{Country::Paraguay};
};

template <>
struct SubregionTraits<PeruSubregion> {
    static constexpr Country kCountry{Country::Peru};
};

template <>
struct SubregionTraits<StKittsAndNevisSubregion> {
    static constexpr Country kCountry{Country::StKittsAndNevis};
};

template <>
struct SubregionTraits<StVincentAndTheGrenadinesSubregion> {
    static constexpr Country kCountry{Country::StVincentAndTheGrenadines};
};

template <>
struct SubregionTraits<SurinameSubregion> {
    static constexpr Country kCountry{Country::Suriname};
};

template <>
struct SubregionTraits<TrinidadAndTobagoSubregion> {
    static constexpr Country kCountry{Country::TrinidadAndTobago};
};

template <>
struct SubregionTraits<TurksAndCaicosIslandsSubregion> {
    static constexpr Country kCountry{Country::TurksAndCaicosIslands};
};

template <>
struct SubregionTraits<UnitedStatesSubregion> {
    static constexpr Country kCountry{Country::UnitedStates};
};

template <>
struct SubregionTraits<UruguaySubregion> {
    static constexpr Country kCountry{Country::Uruguay};
};

template <>
struct SubregionTraits<VenezuelaSubregion> {
    static constexpr Country kCountry{Country::Venezuela};
};

template <>
struct SubregionTraits<ArmeniaSubregion> {
    static constexpr Country kCountry{Country::Armenia};
};

template <>
struct SubregionTraits<BelarusSubregion> {
    static constexpr Country kCountry{Country::Belarus};
};

template <>
struct SubregionTraits<GeorgiaSubregion> {
    static constexpr Country kCountry{Country::Georgia};
};

template <>
struct SubregionTraits<KosovoSubregion> {
    static constexpr Country kCountry{Country::Kosovo};
};

template <>
struct SubregionTraits<AbkhaziaSubregion> {
    static constexpr Country kCountry{Country::Abkhazia};
};

template <>
struct SubregionTraits<ArtsakhSubregion> {
    static constexpr Country kCountry{Country::Artsakh};
};

template <>
struct SubregionTraits<CataloniaSubregion> {
    static constexpr Country kCountry{Country::Catalonia};
};

template <>
struct SubregionTraits<NorthernCyprusSubregion> {
    static constexpr Country kCountry{Country::NorthernCyprus};
};

template <>
struct SubregionTraits<EnglandSubregion> {
    static constexpr Country kCountry{Country::England};
};

template <>
struct SubregionTraits<SouthOssetiaSubregion> {
    static constexpr Country kCountry{Country::SouthOssetia};
};

template <>
struct SubregionTraits<TransnistriaSubregion> {
    static constexpr Country kCountry{Country::Transnistria};
};

template <>
struct SubregionTraits<BougainvilleSubregion> {
    static constexpr Country kCountry{Country::Bougainville};
};

template <>
struct SubregionTraits<FaroeIslandsSubregion> {
    static constexpr Country kCountry{Country::FaroeIslands};
};

template <>
struct SubregionTraits<AlbaniaSubregion> {
    static constexpr Country kCountry{Country::Albania};
};

template <>
struct SubregionTraits<AustraliaSubregion> {
    static constexpr Country kCountry{Country::Australia};
};

template <>
struct SubregionTraits<AustriaSubregion> {
    static constexpr Country kCountry{Country::Austria};
};

template <>
struct SubregionTraits<BelgiumSubregion> {
    static constexpr Country kCountry{Country::Belgium};
};

template <>
struct SubregionTraits<BosniaAndHerzegovinaSubregion> {
    static constexpr Country kCountry{Country::BosniaAndHerzegovina};
};

template <>
struct SubregionTraits<BotswanaSubregion> {
    static constexpr Country kCountry{Country::Botswana};
};

template <>
struct SubregionTraits<BulgariaSubregion> {
    static constexpr Country kCountry{Country::Bulgaria};
};

template <>
struct SubregionTraits<CroatiaSubregion> {
    static constexpr Country kCountry{Country::Croatia};
};

template <>
struct SubregionTraits<CyprusSubregion> {
    static constexpr Country kCountry{Country::Cyprus};
};

template <>
struct SubregionTraits<CzechiaSubregion> {
    static constexpr Country kCountry{Country::Czechia};
};

template <>
struct SubregionTraits<DenmarkSubregion> {
    static constexpr Country kCountry{Country::Denmark};
};

template <>
struct SubregionTraits<EstoniaSubregion> {
    static constexpr Country kCountry{Country::Estonia};
};

template <>
struct SubregionTraits<FinlandSubregion> {
    static constexpr Country kCountry{Country::Finland};
};

template <>
struct SubregionTraits<FranceSubregion> {
    static constexpr Country kCountry{Country::France};
};

template <>
struct SubregionTraits<GermanySubregion> {
    static constexpr Country kCountry{Country::Germany};
};

template <>
struct SubregionTraits<GreeceSubregion> {
    static constexpr Country kCountry{Country::Greece};
};

template <>
struct SubregionTraits<HungarySubregion> {
    static constexpr Country kCountry{Country::Hungary};
};

template <>
struct SubregionTraits<IcelandSubregion> {
    static constexpr Country kCountry{Country::Iceland};
};

template <>
struct SubregionTraits<IrelandSubregion> {
    static constexpr Country kCountry{Country::Ireland};
};

template <>
struct SubregionTraits<ItalySubregion> {
    static constexpr Country kCountry{Country::Italy};
};

template <>
struct SubregionTraits<LatviaSubregion> {
    static constexpr Country kCountry{Country::Latvia};
};

template <>
struct SubregionTraits<LesothoSubregion> {
    static constexpr Country kCountry{Country::Lesotho};
};

template <>
struct SubregionTraits<LiechtensteinSubregion> {
    static constexpr Country kCountry{Country::Liechtenstein};
};

template <>
struct SubregionTraits<LithuaniaSubregion> {
    static constexpr Country kCountry{Country::Lithuania};
};

template <>
struct SubregionTraits<LuxembourgSubregion> {
    static constexpr Country kCountry{Country::Luxembourg};
};

template <>
struct SubregionTraits<NorthMacedoniaSubregion> {
    static constexpr Country kCountry{Country::NorthMacedonia};
};

template <>
struct SubregionTraits<MaltaSubregion> {
    static constexpr Country kCountry{Country::Malta};
};

template <>
struct SubregionTraits<MontenegroSubregion> {
    static constexpr Country kCountry{Country::Montenegro};
};

template <>
struct SubregionTraits<MozambiqueSubregion> {
    static constexpr Country kCountry{Country::Mozambique};
};

template <>
struct SubregionTraits<NamibiaSubregion> {
    static constexpr Country kCountry{Country::Namibia};
};

template <>
struct SubregionTraits<NetherlandsSubregion> {
    static constexpr Country kCountry{Country::Netherlands};
};

template <>
struct SubregionTraits<NewZealandSubregion> {
    static constexpr Country kCountry{Country::NewZealand};
};

template <>
struct SubregionTraits<NorwaySubregion> {
    static constexpr Country kCountry{Country::Norway};
};

template <>
struct SubregionTraits<PolandSubregion> {
    static constexpr Country kCountry{Country::Poland};
};

template <>
struct SubregionTraits<PortugalSubregion> {
    static constexpr Country kCountry{Country::Portugal};
};

template <>
struct SubregionTraits<RomaniaSubregion> {
    static constexpr Country kCountry{Country::Romania};
};

template <>
struct SubregionTraits<RussiaSubregion> {
    static constexpr Country kCountry{Country::Russia};
};

template <>
struct SubregionTraits<SerbiaSubregion> {
    static constexpr Country kCountry{Country::Serbia};
};

template <>
struct SubregionTraits<SlovakiaSubregion> {
    static constexpr Country kCountry{Country::Slovakia};
};

template <>
struct SubregionTraits<SloveniaSubregion> {
    static constexpr Country kCountry{Country::Slovenia};
};

template <>
struct SubregionTraits<SouthAfricaSubregion> {
    static constexpr Country kCountry{Country::SouthAfrica};
};

template <>
struct SubregionTraits<SpainSubregion> {
    static constexpr Country kCountry{Country::Spain};
};

template <>
struct SubregionTraits<EswatiniSubregion> {
    static constexpr Country kCountry{Country::Eswatini};
};

template <>
struct SubregionTraits<SwedenSubregion> {
    static constexpr Country kCountry{Country::Sweden};
};

template <>
struct SubregionTraits<SwitzerlandSubregion> {
    static constexpr Country kCountry{Country::Switzerland};
};

template <>
struct SubregionTraits<TurkeySubregion> {
    static constexpr Country kCountry{Country::Turkey};
};

template <>
struct SubregionTraits<UnitedKingdomSubregion> {
    static constexpr Country kCountry{Country::UnitedKingdom};
};

template <>
struct SubregionTraits<ZambiaSubregion> {
    static constexpr Country kCountry{Country::Zambia};
};

template <>
struct SubregionTraits<ZimbabweSubregion> {
    static constexpr Country kCountry{Country::Zimbabwe};
};

template <>
struct SubregionTraits<AzerbaijanSubregion> {
    static constexpr Country kCountry{Country::Azerbaijan};
};

template <>
struct SubregionTraits<MauritaniaSubregion> {
    static constexpr Country kCountry{Country::Mauritania};
};

template <>
struct SubregionTraits<MaliSubregion> {
    static constexpr Country kCountry{Country::Mali};
};

template <>
struct SubregionTraits<NigerSubregion> {
    static constexpr Country kCountry{Country::Niger};
};

template <>
struct SubregionTraits<ChadSubregion> {
    static constexpr Country kCountry{Country::Chad};
};

template <>
struct SubregionTraits<SudanSubregion> {
    static constexpr Country kCountry{Country::Sudan};
};

template <>
struct SubregionTraits<EritreaSubregion> {
    static constexpr Country kCountry{Country::Eritrea};
};

template <>
struct SubregionTraits<DjiboutiSubregion> {
    static constexpr Country kCountry{Country::Djibouti};
};

template <>
struct SubregionTraits<SomaliaSubregion> {
    static constexpr Country kCountry{Country::Somalia};
};

template <>
struct SubregionTraits<AndorraSubregion> {
    static constexpr Country kCountry{Country::Andorra};
};

template <>
struct SubregionTraits<TaiwanSubregion> {
    static constexpr Country kCountry{Country::Taiwan};
};

template <>
struct SubregionTraits<CambodiaSubregion> {
    static constexpr Country kCountry{Country::Cambodia};
};

template <>
struct SubregionTraits<LaosSubregion> {
    static constexpr Country kCountry{Country::Laos};
};

template <>
struct SubregionTraits<MongoliaSubregion> {
    static constexpr Country kCountry{Country::Mongolia};
};

template <>
struct SubregionTraits<MyanmarSubregion> {
    static constexpr Country kCountry{Country::Myanmar};
};

template <>
struct SubregionTraits<NepalSubregion> {
    static constexpr Country kCountry{Country::Nepal};
};

template <>
struct SubregionTraits<VietnamSubregion> {
    static constexpr Country kCountry{Country::Vietnam};
};

template <>
struct SubregionTraits<NorthKoreaSubregion> {
    static constexpr Country kCountry{Country::NorthKorea};
};

template <>
struct SubregionTraits<SouthKoreaSubregion> {
    static constexpr Country kCountry{Country::SouthKorea};
};

template <>
struct SubregionTraits<BangladeshSubregion> {
    static constexpr Country kCountry{Country::Bangladesh};
};

template <>
struct SubregionTraits<BhutanSubregion> {
    static constexpr Country kCountry{Country::Bhutan};
};

template <>
struct SubregionTraits<BruneiSubregion> {
    static constexpr Country kCountry{Country::Brunei};
};

template <>
struct SubregionTraits<MaldivesSubregion> {
    static constexpr Country kCountry{Country::Maldives};
};

template <>
struct SubregionTraits<SriLankaSubregion> {
    static constexpr Country kCountry{Country::SriLanka};
};

template <>
struct SubregionTraits<TimorLesteSubregion> {
    static constexpr Country kCountry{Country::TimorLeste};
};

template <>
struct SubregionTraits<HongKongSubregion> {
    static constexpr Country kCountry{Country::HongKong};
};

template <>
struct SubregionTraits<CookIslandsSubregion> {
    static constexpr Country kCountry{Country::CookIslands};
};

template <>
struct SubregionTraits<NorthernMarianaIslandsSubregion> {
    static constexpr Country kCountry{Country::NorthernMarianaIslands};
};

template <>
struct SubregionTraits<AmericanSamoaSubregion> {
    static constexpr Country kCountry{Country::AmericanSamoa};
};

template <>
struct SubregionTraits<IndonesiaSubregion> {
    static constexpr Country kCountry{Country::Indonesia};
};

template <>
struct SubregionTraits<ThailandSubregion> {
    static constexpr Country kCountry{Country::Thailand};
};

template <>
struct SubregionTraits<PhilippinesSubregion> {
    static constexpr Country kCountry{Country::Philippines};
};

template <>
struct SubregionTraits<MalaysiaSubregion> {
    static constexpr Country kCountry{Country::Malaysia};
};

template <>
struct SubregionTraits<SaintBarthelemySubregion> {
    static constexpr Country kCountry{Country::SaintBarthelemy};
};

template <>
struct SubregionTraits<SaintPierreAndMiquelonSubregion> {
    static constexpr Country kCountry{Country::SaintPierreAndMiquelon};
};

template <>
struct SubregionTraits<ChinaSubregion> {
    static constexpr Country kCountry{Country::China};
};

template <>
struct SubregionTraits<AfghanistanSubregion> {
    static constexpr Country kCountry{Country::Afghanistan};
};

template <>
struct SubregionTraits<KazakhstanSubregion> {
    static constexpr Country kCountry{Country::Kazakhstan};
};

template <>
struct SubregionTraits<KyrgyzstanSubregion> {
    static constexpr Country kCountry{Country::Kyrgyzstan};
};

template <>
struct SubregionTraits<PakistanSubregion> {
    static constexpr Country kCountry{Country::Pakistan};
};

template <>
struct SubregionTraits<TajikistanSubregion> {
    static constexpr Country kCountry{Country::Tajikistan};
};

template <>
struct SubregionTraits<TurkmenistanSubregion> {
    static constexpr Country kCountry{Country::Turkmenistan};
};

template <>
struct SubregionTraits<UzbekistanSubregion> {
    static constexpr Country kCountry{Country::Uzbekistan};
};

template <>
struct SubregionTraits<UAESubregion> {
    static constexpr Country kCountry{Country::UAE};
};

template <>
struct SubregionTraits<IndiaSubregion> {
    static constexpr Country kCountry{Country::India};
};

template <>
struct SubregionTraits<EgyptSubregion> {
    static constexpr Country kCountry{Country::Egypt};
};

template <>
struct SubregionTraits<OmanSubregion> {
    static constexpr Country kCountry{Country::Oman};
};

template <>
struct SubregionTraits<QatarSubregion> {
    static constexpr Country kCountry{Country::Qatar};
};

template <>
struct SubregionTraits<KuwaitSubregion> {
    static constexpr Country kCountry{Country::Kuwait};
};

template <>
struct SubregionTraits<SaudiArabiaSubregion> {
    static constexpr Country kCountry{Country::SaudiArabia};
};

template <>
struct SubregionTraits<SyriaSubregion> {
    static constexpr Country kCountry{Country::Syria};
};

template <>
struct SubregionTraits<BahrainSubregion> {
    static constexpr Country kCountry{Country::Bahrain};
};

template <>
struct SubregionTraits<JordanSubregion> {
    static constexpr Country kCountry{Country::Jordan};
};

template <>
struct SubregionTraits<IranSubregion> {
    static constexpr Country kCountry{Country::Iran};
};

template <>
struct SubregionTraits<IraqSubregion> {
    static constexpr Country kCountry{Country::Iraq};
};

template <>
struct SubregionTraits<IsraelSubregion> {
    static constexpr Country kCountry{Country::Israel};
};

template <>
struct SubregionTraits<LebanonSubregion> {
    static constexpr Country kCountry{Country::Lebanon};
};

template <>
struct SubregionTraits<PalestineSubregion> {
    static constexpr Country kCountry{Country::Palestine};
};

template <>
struct SubregionTraits<YemenSubregion> {
    static constexpr Country kCountry{Country::Yemen};
};

template <>
struct SubregionTraits<FrenchPolynesiaSubregion> {
    static constexpr Country kCountry{Country::FrenchPolynesia};
};

template <>
struct SubregionTraits<NewCaledoniaSubregion> {
    static constexpr Country kCountry{Country::NewCaledonia};
};

template <>
struct SubregionTraits<WallisAndFutunaSubregion> {
    static constexpr Country kCountry{Country::WallisAndFutuna};
};

template <>
struct SubregionTraits<NigeriaSubregion> {
    static constexpr Country kCountry{Country::Nigeria};
};

template <>
struct SubregionTraits<AngolaSubregion> {
    static constexpr Country kCountry{Country::Angola};
};

template <>
struct SubregionTraits<GhanaSubregion> {
    static constexpr Country kCountry{Country::Ghana};
};

template <>
struct SubregionTraits<TogoSubregion> {
    static constexpr Country kCountry{Country::Togo};
};

template <>
struct SubregionTraits<BeninSubregion> {
    static constexpr Country kCountry{Country::Benin};
};

template <>
struct SubregionTraits<BurkinaFasoSubregion> {
    static constexpr Country kCountry{Country::BurkinaFaso};
};

template <>
struct SubregionTraits<IvoryCoastSubregion> {
    static constexpr Country kCountry{Country::IvoryCoast};
};

template <>
struct SubregionTraits<LiberiaSubregion> {
    static constexpr Country kCountry{Country::Liberia};
};

template <>
struct SubregionTraits<SierraLeoneSubregion> {
    static constexpr Country kCountry{Country::SierraLeone};
};

template <>
struct SubregionTraits<GuineaSubregion> {
    static constexpr Country kCountry{Country::Guinea};
};

template <>
struct SubregionTraits<GuineaBissauSubregion> {
    static constexpr Country kCountry{Country::GuineaBissau};
};

template <>
struct SubregionTraits<SenegalSubregion> {
    static constexpr Country kCountry{Country::Senegal};
};

template <>
struct SubregionTraits<TheGambiaSubregion> {
    static constexpr Country kCountry{Country::TheGambia};
};

template <>
struct SubregionTraits<CapeVerdeSubregion> {
    static constexpr Country kCountry{Country::CapeVerde};
};

template <>
struct SubregionTraits<SaintHelenaAscensionAndTristanDaCunhaSubregion> {
    static constexpr Country kCountry{Country::SaintHelenaAscensionAndTristanDaCunha};
};

template <>
struct SubregionTraits<MoldovaSubregion> {
    static constexpr Country kCountry{Country::Moldova};
};

template <>
struct SubregionTraits<UkraineSubregion> {
    static constexpr Country kCountry{Country::Ukraine};
};

template <>
struct SubregionTraits<CameroonSubregion> {
    static constexpr Country kCountry{Country::Cameroon};
};

template <>
struct SubregionTraits<CentralAfricanRepublicSubregion> {
    static constexpr Country kCountry{Country::CentralAfricanRepublic};
};

template <>
struct SubregionTraits<DemocraticRepublicOfTheCongoSubregion> {
    static constexpr Country kCountry{Country::DemocraticRepublicOfTheCongo};
};

template <>
struct SubregionTraits<RepublicOfTheCongoSubregion> {
    static constexpr Country kCountry{Country::RepublicOfTheCongo};
};

template <>
struct SubregionTraits<EquatorialGuineaSubregion> {
    static constexpr Country kCountry{Country::EquatorialGuinea};
};

template <>
struct SubregionTraits<GabonSubregion> {
    static constexpr Country kCountry{Country::Gabon};
};

template <>
struct SubregionTraits<SaoTomeAndPrincipeSubregion> {
    static constexpr Country kCountry{Country::SaoTomeAndPrincipe};
};

template <>
struct SubregionTraits<AlgeriaSubregion> {
    static constexpr Country kCountry{Country::Algeria};
};

template <>
struct SubregionTraits<EthiopiaSubregion> {
    static constexpr Country kCountry{Country::Ethiopia};
};

template <>
struct SubregionTraits<LibyaSubregion> {
    static constexpr Country kCountry{Country::Libya};
};

template <>
struct SubregionTraits<MoroccoSubregion> {
    static constexpr Country kCountry{Country::Morocco};
};

template <>
struct SubregionTraits<SouthSudanSubregion> {
    static constexpr Country kCountry{Country::SouthSudan};
};

template <>
struct SubregionTraits<TunisiaSubregion> {
    static constexpr Country kCountry{Country::Tunisia};
};

template <>
struct SubregionTraits<SahrawiArabDemocraticRepublicSubregion> {
    static constexpr Country kCountry{Country::SahrawiArabDemocraticRepublic};
};

template <>
struct SubregionTraits<SomalilandSubregion> {
    static constexpr Country kCountry{Country::Somaliland};
};

template <>
struct SubregionTraits<CubaSubregion> {
    static constexpr Country kCountry{Country::Cuba};
};

template <>
struct SubregionTraits<BurundiSubregion> {
    static constexpr Country kCountry{Country::Burundi};
};

template <>
struct SubregionTraits<ComorosSubregion> {
    static constexpr Country kCountry{Country::Comoros};
};

template <>
struct SubregionTraits<KenyaSubregion> {
    static constexpr Country kCountry{Country::Kenya};
};

template <>
struct SubregionTraits<MadagascarSubregion> {
    static constexpr Country kCountry{Country::Madagascar};
};

template <>
struct SubregionTraits<MalawiSubregion> {
    static constexpr Country kCountry{Country::Malawi};
};

template <>
struct SubregionTraits<RwandaSubregion> {
    static constexpr Country kCountry{Country::Rwanda};
};

template <>
struct SubregionTraits<TanzaniaSubregion> {
    static constexpr Country kCountry{Country::Tanzania};
};

template <>
struct SubregionTraits<UgandaSubregion> {
    static constexpr Country kCountry{Country::Uganda};
};

template <>
struct SubregionTraits<FrenchSouthernAndAntarcticLandsSubregion> {
    static constexpr Country kCountry{Country::FrenchSouthernAndAntarcticLands};
};

template <>
struct SubregionTraits<BritishAntarcticTerritorySubregion> {
    static constexpr Country kCountry{Country::BritishAntarcticTerritory};
};

template <>
struct SubregionTraits<FederatedStatesOfMicronesiaSubregion> {
    static constexpr Country kCountry{Country::FederatedStatesOfMicronesia};
};

template <>
struct SubregionTraits<FijiSubregion> {
    static constexpr Country kCountry{Country::Fiji};
};

template <>
struct SubregionTraits<KiribatiSubregion> {
    static constexpr Country kCountry{Country::Kiribati};
};

template <>
struct SubregionTraits<MarshallIslandsSubregion> {
    static constexpr Country kCountry{Country::MarshallIslands};
};

template <>
struct SubregionTraits<PalauSubregion> {
    static constexpr Country kCountry{Country::Palau};
};

template <>
struct SubregionTraits<PapuaNewGuineaSubregion> {
    static constexpr Country kCountry{Country::PapuaNewGuinea};
};

template <>
struct SubregionTraits<SamoaSubregion> {
    static constexpr Country kCountry{Country::Samoa};
};

template <>
struct SubregionTraits<SolomonIslandsSubregion> {
    static constexpr Country kCountry{Country::SolomonIslands};
};

template <>
struct SubregionTraits<TokelauSubregion> {
    static constexpr Country kCountry{Country::Tokelau};
};

template <>
struct SubregionTraits<TongaSubregion> {
    static constexpr Country kCountry{Country::Tonga};
};

template <>
struct SubregionTraits<TuvaluSubregion> {
    static constexpr Country kCountry{Country::Tuvalu};
};

template <>
struct SubregionTraits<VanuatuSubregion> {
    static constexpr Country kCountry{Country::Vanuatu};
};

template <>
struct SubregionTraits<CocosKeelingIslandsSubregion> {
    static constexpr Country kCountry{Country::CocosKeelingIslands};
};

template <>
struct SubregionTraits<GreenlandSubregion> {
    static constexpr Country kCountry{Country::Greenland};
};

enum class SubregionError {
    NonexistentSubregion,
    NonexistentCountry,
};

template <typename T>
using IsSubregionEnum = decltype(SubregionTraits<T>::kCountry);

/// @brief Represents a subregion of a country.
///
/// Countries with subregions use their own enum (e.g. `UnitedStatesSubregion`), which converts
/// implicitly into a Subregion. Countries without subregions (and Country::NotSet) are represented
/// by constructing a Subregion directly from the Country.
class Subregion {
    Country m_country{Country::NotSet};
    /// @brief Index of the subregion within its country's subregion enum (0 if it has none).
    std::uint8_t m_index{};

    constexpr Subregion(Country country, std::uint8_t index);

public:
    /// @brief Constructs the Country::NotSet subregion.
    constexpr Subregion() = default;

    /// @brief Constructs the subregion of a country that has no subregions, or the default
    /// subregion of a country that does.
    explicit constexpr Subregion(Country country);

    template <typename T, typename = IsSubregionEnum<T>>
    constexpr Subregion(T subregion) // NOLINT(google-explicit-constructor)
        : m_country{SubregionTraits<T>::kCountry}, m_index{static_cast<std::uint8_t>(subregion)} {}

    /// @brief Converts a raw country ID and subregion ID into a Subregion.
    [[nodiscard]] static std::variant<Subregion, SubregionError> fromBytes(std::uint8_t countryId,
            std::uint8_t subregionId);

    /// @brief Converts a raw subregion ID of the given country into a Subregion.
    [[nodiscard]] static std::variant<Subregion, SubregionError> fromByte(Country country,
            std::uint8_t subregionId);

    /// @brief Constructs a Subregion from its country and its index within the country's
    /// subregion enum, if the index is in range.
    [[nodiscard]] static std::optional<Subregion> fromIndex(Country country, std::uint8_t index);

    [[nodiscard]] constexpr Country country() const {
        return m_country;
    }

    /// @brief Returns the index of the subregion within its country's subregion enum.
    [[nodiscard]] constexpr std::uint8_t index() const {
        return m_index;
    }

    /// @brief Returns the subregion as the given per-country subregion enum, if it belongs to
    /// that enum's country.
    template <typename T, typename = IsSubregionEnum<T>>
    [[nodiscard]] constexpr std::optional<T> get() const {
        if (m_country != SubregionTraits<T>::kCountry) {
            return std::nullopt;
        }
        return static_cast<T>(m_index);
    }

    /// @brief Returns the raw subregion ID stored in ghost files.
    [[nodiscard]] std::uint8_t toByte() const;

    /// @brief Returns the display name of the subregion.
    [[nodiscard]] std::string_view name() const;

    constexpr bool operator==(const Subregion &other) const {
        return m_country == other.m_country && m_index == other.m_index;
    }

    constexpr bool operator!=(const Subregion &other) const {
        return !(*this == other);
    }
};

constexpr Subregion::Subregion(const Country country, const std::uint8_t index)
    : m_country{country}, m_index{index} {}

constexpr Subregion::Subregion(const Country country) : m_country{country} {}

[[nodiscard]] inline std::uint8_t toByte(const Subregion subregion) {
    return subregion.toByte();
}

[[nodiscard]] inline std::string_view toString(const Subregion subregion) {
    return subregion.name();
}

inline std::ostream &operator<<(std::ostream &out, const Subregion subregion) {
    return out << subregion.name();
}

template <typename T, typename = IsSubregionEnum<T>>
[[nodiscard]] std::uint8_t toByte(const T subregion) {
    return Subregion{subregion}.toByte();
}

template <typename T, typename = IsSubregionEnum<T>>
[[nodiscard]] std::string_view toString(const T subregion) {
    return Subregion{subregion}.name();
}

template <typename T, typename = IsSubregionEnum<T>>
std::ostream &operator<<(std::ostream &out, const T subregion) {
    return out << Subregion{subregion}.name();
}

/// @brief Converts a raw subregion ID into the given per-country subregion enum.
template <typename T, typename = IsSubregionEnum<T>>
[[nodiscard]] std::variant<T, SubregionError> subregionFromByte(const std::uint8_t byte) {
    const auto subregion{Subregion::fromByte(SubregionTraits<T>::kCountry, byte)};
    if (std::holds_alternative<SubregionError>(subregion)) {
        return std::get<SubregionError>(subregion);
    }
    return *std::get<Subregion>(subregion).template get<T>();
}

} // namespace rkg::header::location

#endif // RKG_SUBREGION_HPP
