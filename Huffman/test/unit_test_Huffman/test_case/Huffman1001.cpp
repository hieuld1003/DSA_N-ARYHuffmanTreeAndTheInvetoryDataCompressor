#include "../unit_test_Huffman.hpp"

bool UNIT_TEST_Huffman::Huffman1001()
{
    string name = "Huffman1001";
    stringstream output;
    //! data ------------------------------------
    
    streambuf* oldCout = cout.rdbuf();
    cout.rdbuf(output.rdbuf());

    InventoryManager manager;
    List1D<InventoryAttribute> attrs;
    attrs.add(InventoryAttribute("weight", 2.5));
    attrs.add(InventoryAttribute("voltage", 12.0));
    manager.addProduct(attrs, "Gadget", 50);

    InvCompressor compressor(&manager);
    compressor.buildHuffman();

    string productStr = compressor.productToString(attrs, "Gadget");
    cout << "Product string: " << productStr << endl;

    compressor.printHuffmanTable();

    string encoded = compressor.encodeHuffman(attrs, "Gadget");
    cout << "Encoded product: " << encoded << endl;

    cout.rdbuf(oldCout);
    //! remove data -----------------------------

    //! expect ----------------------------------
    string expect = R"(Product string: Gadget:(weight: 2.500000), (voltage: 12.000000)
'd' : 320
'e' : 22
'g' : 23
'G' : 313
'h' : 321
'i' : 322
'(' : 333
')' : 00
'l' : 323
',' : 310
'o' : 330
'.' : 01
'0' : 1
'1' : 311
'2' : 02
't' : 30
'v' : 331
'5' : 312
'w' : 332
':' : 21
'a' : 03
' ' : 20
Encoded product: 313033202322302133333222322233213021200201312111110031020333331330323300323222120311020111111100)";

    //! result ----------------------------------
    return printResult(output.str(), expect, name);
}