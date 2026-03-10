#include "../unit_test_Huffman.hpp"

bool UNIT_TEST_Huffman::Huffman1002()
{
    string name = "Huffman1002";
    stringstream output;
    //! data ------------------------------------
    
    // Redirect cout to capture console output
    streambuf* oldCout = cout.rdbuf();
    cout.rdbuf(output.rdbuf());
    
    InventoryManager manager;

    List1D<InventoryAttribute> carAttrs;
    carAttrs.add(InventoryAttribute("speed", 88.0));
    manager.addProduct(carAttrs, "Car", 1);

    List1D<InventoryAttribute> batteryAttrs;
    batteryAttrs.add(InventoryAttribute("capacity", 250.0));
    batteryAttrs.add(InventoryAttribute("voltage", 12.0));
    manager.addProduct(batteryAttrs, "Battery", 5);

    InvCompressor compressor(&manager);

    string carStr = compressor.productToString(carAttrs, "Car");
    string batteryStr = compressor.productToString(batteryAttrs, "Battery");

    cout << "Car string: " << carStr << endl;
    cout << "Battery string: " << batteryStr << endl;

    compressor.buildHuffman();
    compressor.printHuffmanTable();

    string encodedCar = compressor.encodeHuffman(carAttrs, "Car");
    string encodedBattery = compressor.encodeHuffman(batteryAttrs, "Battery");

    cout << "Encoded Car: " << encodedCar << endl;
    cout << "Encoded Battery: " << encodedBattery << endl;
    
    // Restore cout
    cout.rdbuf(oldCout);

    //! remove data -----------------------------

    //! expect ----------------------------------
    string expect = R"(Car string: Car:(speed: 88.000000)
Battery string: Battery:(capacity: 250.000000), (voltage: 12.000000)
'\x00' : 020
'1' : 022
'c' : 323
'2' : 321
'd' : 122
'e' : 10
'5' : 023
'g' : 123
'i' : 130
'8' : 322
':' : 30
'l' : 131
'o' : 132
'p' : 330
'r' : 331
'B' : 120
's' : 133
'C' : 121
't' : 11
'v' : 320
'y' : 332
' ' : 03
'(' : 333
')' : 00
',' : 021
'.' : 01
'0' : 2
'a' : 31
Encoded Car: 1213133130333133330101012230033223220122222200
Encoded Battery: 12031111110331332303333233133031323130113323003321023201222222000210333332013213111311231030030223210122222200)";

    //! result ----------------------------------
    return printResult(output.str(), expect, name);
}