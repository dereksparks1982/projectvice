#pragma once

// IDs 1-5 remain reserved for cars in version 9 saves.
constexpr unsigned citySpriteCount=118, cityModelOffset=5;
constexpr bool citySpriteFacesLeft(unsigned sprite){
 return sprite==51||sprite==73||sprite==81||sprite==102;
}
struct CityVehicleDesign { unsigned sprite; int type; U color; const char *paint; };
constexpr CityVehicleDesign cityVehicleDesigns[]={
 {1,ParkedCar,0x428ac1,"BLUE"},{2,ParkedCar,0x3d633b,"GREEN"},
 {5,ParkedCar,0x792e39,"RED"},{7,ParkedCar,0xba3030,"RED"},
 {8,ParkedCar,0xdb702d,"ORANGE"},{9,ParkedCar,0xb5b7ba,"SILVER"},
 {10,ParkedCar,0x25477a,"BLUE"},{12,ParkedCar,0x747c45,"GREEN"},
 {13,ParkedCar,0x303036,"BLACK"},{14,ParkedCar,0x73447e,"PURPLE"},
 {15,ParkedCar,0xc17a58,"ORANGE"},{16,ParkedCar,0xbcc0ba,"SILVER"},
 {17,ParkedCar,0xc9bb90,"TAN"},{18,ParkedCar,0x8c2934,"RED"},
 {28,ParkedCar,0x278fcb,"BLUE"},{30,ParkedCar,0x962d2b,"RED"},
 {31,ParkedCar,0x619657,"GREEN"},{33,ParkedCar,0xa0c9a8,"GREEN"},
 {36,ParkedCar,0x434c5e,"GRAY"},{37,ParkedCar,0xc7c8c8,"SILVER"},
 {46,ParkedCar,0x3388c2,"BLUE"},{48,ParkedCar,0x2d3030,"BLACK"},
 {49,ParkedCar,0xe2e4df,"WHITE"},{53,ParkedCar,0x69bd34,"GREEN"},
 {57,ParkedCar,0xa2a9ae,"SILVER"},{58,ParkedCar,0x783c92,"PURPLE"},
 {70,ParkedCar,0x877254,"TAN"},{75,ParkedCar,0x3d4c61,"BLUE"},
 {78,ParkedCar,0xb46a32,"ORANGE"},{80,ParkedCar,0xa94440,"RED"},
 {82,ParkedCar,0xc5ac82,"TAN"},{83,ParkedCar,0x287dbb,"BLUE"},
 {84,ParkedCar,0xe0b836,"YELLOW"},{85,ParkedCar,0xb3313d,"RED"},
 {86,ParkedCar,0xe0e1dc,"WHITE"},{87,ParkedCar,0xe66a29,"ORANGE"},
 {88,ParkedCar,0xb9362f,"RED"},{90,ParkedCar,0x30333a,"BLACK"},
 {92,ParkedCar,0xb6b8b4,"SILVER"},{93,ParkedCar,0x3b7946,"GREEN"},
 {94,ParkedCar,0xd7d0bc,"WHITE"},{95,ParkedCar,0xbabfc4,"SILVER"},
 {96,ParkedCar,0xc1c4c0,"SILVER"},{97,ParkedCar,0x78a879,"GREEN"},
 {98,ParkedCar,0x72a36a,"GREEN"},{100,ParkedCar,0xadb2b8,"SILVER"},
 {103,ParkedCar,0x887563,"BROWN"},{104,ParkedCar,0xc7423b,"RED"},
 {105,ParkedCar,0xb63c39,"RED"},{106,ParkedCar,0x7d3445,"RED"},
 {107,ParkedCar,0xd16f33,"ORANGE"},{108,ParkedCar,0xcbb68e,"TAN"},
 {109,ParkedCar,0x9d8b72,"BROWN"},{112,ParkedCar,0xd9cdae,"TAN"},
 {113,ParkedCar,0x344c66,"BLUE"},{114,ParkedCar,0x77977b,"GREEN"},
 {115,ParkedCar,0xe5be38,"YELLOW"},
 {3,ParkedPickup,0xb69b77,"TAN"},{51,ParkedPickup,0xb84336,"RED"},
 {73,ParkedPickup,0xa18b69,"TAN"},{81,ParkedPickup,0x527a52,"GREEN"},
 {102,ParkedPickup,0x78343a,"RED"},
 {11,ParkedVan,0xe6e5df,"WHITE"},{19,ParkedVan,0xe4e4dc,"WHITE"},
 {26,ParkedVan,0xdcded9,"WHITE"},{44,ParkedVan,0xe1e0db,"WHITE"},
 {69,ParkedVan,0xc8d7cb,"WHITE"},{76,ParkedVan,0xe0e0d9,"WHITE"},
 {111,ParkedVan,0x7ba9bb,"BLUE"}
};
