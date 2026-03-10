#ifndef INVENTORY_COMPRESSOR_H
#define INVENTORY_COMPRESSOR_H

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <utility>
#include "inventory.h"
#include "hash/xMap.h"
#include "heap/Heap.h"
#include "list/XArrayList.h"
//! thêm này vô để chạy test
namespace std {
    inline ostream& operator<<(ostream& os, const pair<char, int>& p) {
        os << "(" << p.first << ", " << p.second << ")";
        return os;
    }
}

template<int treeOrder>
class HuffmanTree {
public:
    struct HuffmanNode {
        char symbol;
        int freq;
        XArrayList<HuffmanNode*> children;

        HuffmanNode(char s, int f); //Leaf node
        HuffmanNode(int f, const  XArrayList<HuffmanNode*>& childs); //Internal node
    };

    HuffmanTree();
    ~HuffmanTree();

    void build(XArrayList<pair<char, int>>& symbolsFreqs);
    void generateCodes(xMap<char, std::string>& table);
    std::string decode(const std::string& huffmanCode);
    // thêm hàm
    void deleteNode(HuffmanNode* node);
    void generateCodesRec(HuffmanNode* node, std::string code, xMap<char, std::string>& table);
    //

private:
    HuffmanNode* root;
};

template<int treeOrder>
class InventoryCompressor {
public:
    InventoryCompressor(InventoryManager* manager);
    ~InventoryCompressor();

    void buildHuffman();
    void printHuffmanTable();
    std::string productToString(const List1D<InventoryAttribute>& attributes, const std::string& name);
    std::string encodeHuffman(const List1D<InventoryAttribute>& attributes, const std::string& name);
    std::string decodeHuffman(const std::string& huffmanCode, List1D<InventoryAttribute>& attributesOutput, std::string& nameOutput);

private:
    xMap<char, std::string>* huffmanTable;
    InventoryManager* invManager;
    HuffmanTree<treeOrder>* tree;
};


#endif // INVENTORY_COMPRESSOR_H

template <int treeOrder>
HuffmanTree<treeOrder>::HuffmanNode::HuffmanNode(char s, int f) {
    this->symbol = s;
    this->freq = f;
}

template <int treeOrder>
HuffmanTree<treeOrder>::HuffmanNode::HuffmanNode(int f, const XArrayList<HuffmanNode*>& childs) {
    this->symbol = '\0';
    this->freq = f;
    this->children = childs;
}

template <int treeOrder>
void HuffmanTree<treeOrder>::deleteNode(HuffmanNode* node) {
    if (node == nullptr) return;
    
    for (int i = 0; i < node->children.size(); i++) {
        deleteNode(node->children.get(i));
    }
    
    delete node;
}

template <int treeOrder>
void HuffmanTree<treeOrder>::generateCodesRec(HuffmanNode* node, std::string code, xMap<char, std::string>& table) {
    if (node == nullptr) return;
    
    if (node->children.size() == 0) {
        if (code.empty()) {
            table.put(node->symbol, "0");
        } else {
            table.put(node->symbol, code);
        }
        return;
    }
    
    for (int i = 0; i < node->children.size(); i++) {
        char hexDigit;
        if (i < 10) {
            hexDigit = '0' + i;  // '0' to '9'
        } else {
            hexDigit = 'a' + (i - 10);  // 'a' to 'f'
        }
        
        generateCodesRec(node->children.get(i), code + hexDigit, table);
    }
}

template <int treeOrder>
HuffmanTree<treeOrder>::HuffmanTree()
{
    root = nullptr;
}

template <int treeOrder>
HuffmanTree<treeOrder>::~HuffmanTree()
{
    //TODO
    deleteNode(root);
}

template <int treeOrder>
void HuffmanTree<treeOrder>::build(XArrayList<pair<char, int>>& symbolsFreqs)
{
    //TODO
    deleteNode(root);
    root = nullptr;
    
    if (symbolsFreqs.size() == 0) return;
    
    if (symbolsFreqs.size() == 1) {
        symbolsFreqs.add(make_pair('\0', 0));
    }

    static const int MAX_NODES = 1000;
    static HuffmanNode* nodeArray[MAX_NODES];
    static int orderArray[MAX_NODES];
    static int nodeCount = 0;
    
    for (int i = 0; i < MAX_NODES; i++) {
        nodeArray[i] = nullptr;
        orderArray[i] = 0;
    }
    
    static auto compareNodesFunc = [](HuffmanNode*& a, HuffmanNode*& b) -> int {
        if (a->freq != b->freq) 
            return (a->freq < b->freq) ? -1 : 1;
        
        for (int i = 0; i < nodeCount; i++) {
            if (nodeArray[i] == a) {
                for (int j = 0; j < nodeCount; j++) {
                    if (nodeArray[j] == b) {
                        return (i < j) ? -1 : 1;
                    }
                }
                return -1;
            }
        }
        
        return 0;
    };
    
    Heap<HuffmanNode*> nodeHeap(
        [](HuffmanNode*& a, HuffmanNode*& b) -> int { 
            return compareNodesFunc(a, b); 
        }
    );
    
    int L = symbolsFreqs.size();
    int remainder = (L - 1) % (treeOrder - 1);
    int dummiesNeeded = (remainder == 0) ? 0 : (treeOrder - 1) - remainder;
    
    XArrayList<HuffmanNode*> nodes;
     
    // Normal case - add all symbols from input
    for (int i = 0; i < symbolsFreqs.size(); i++) {
        char symbol = symbolsFreqs.get(i).first;
        int freq = symbolsFreqs.get(i).second;
        HuffmanNode* node = new HuffmanNode(symbol, freq);
        nodes.add(node);
    }
    
    // Add dummy nodes with frequency 0 if needed
    for (int i = 0; i < dummiesNeeded; i++) {
        HuffmanNode* dummyNode = new HuffmanNode('\0', 0);
        nodes.add(dummyNode);
    }
    
    // Add all nodes to the heap
    for (int i = 0; i < nodes.size(); i++) {
        if (nodeCount < MAX_NODES) {
            nodeArray[nodeCount] = nodes.get(i);
            orderArray[nodeCount] = nodeCount;
            nodeCount++;
        }
        nodeHeap.push(nodes.get(i));
    }
    
    // Build the Huffman tree
    while (nodeHeap.size() > 1) {
        XArrayList<HuffmanNode*> children;
        int totalFreq = 0;
        
        int nodesToTake = min(treeOrder, nodeHeap.size());
        for (int i = 0; i < nodesToTake; i++) {
            HuffmanNode* node = nodeHeap.pop();
            children.add(node);
            totalFreq += node->freq;
        }
        
        HuffmanNode* internalNode = new HuffmanNode(totalFreq, children);
        if (nodeCount < MAX_NODES) {
            nodeArray[nodeCount] = internalNode;
            orderArray[nodeCount] = nodeCount;
            nodeCount++;
        }
        nodeHeap.push(internalNode);
    }
    
    if (nodeHeap.size() > 0) {
        root = nodeHeap.pop();
    }
}

template <int treeOrder>
void HuffmanTree<treeOrder>::generateCodes(xMap<char, std::string> &table)
{
    //TODO
    string currentCode = "";
    generateCodesRec(root, currentCode, table);
}

template <int treeOrder>
std::string HuffmanTree<treeOrder>::decode(const std::string &huffmanCode)
{
    //TODO
    if (root == nullptr || huffmanCode.empty()) return "\\x00";
    
    string result;
    HuffmanNode* current = root;
    
    for (size_t i = 0; i < huffmanCode.length(); i++) {
        char codeChar = huffmanCode[i];
        int childIndex;
        
        if (isdigit(codeChar)) {
            childIndex = codeChar - '0';
        } else if (codeChar >= 'a' && codeChar <= 'f') {
            childIndex = 10 + (codeChar - 'a');
        } else if (codeChar >= 'A' && codeChar <= 'F') {
            childIndex = 10 + (codeChar - 'A');
        } else {
            return "\\x00";
        }
        
        if (childIndex < 0 || childIndex >= current->children.size()) {
            return "\\x00";
        }
        
        current = current->children.get(childIndex);
        
        if (current->children.size() == 0) {
            if (current->symbol != '\0') { 
                result += current->symbol;
            }
            current = root; 
        }
    }

    if (current != root || result.empty()) {
        return "\\x00";
    }
    
    return result;
}

template <int treeOrder>
InventoryCompressor<treeOrder>::InventoryCompressor(InventoryManager *manager)
{
    //TODO
    this->invManager = manager;
    this->huffmanTable = new xMap<char, string>([](char& c, int size) { return int(c) % size; });
    this->tree = new HuffmanTree<treeOrder>();
}

template <int treeOrder>
InventoryCompressor<treeOrder>::~InventoryCompressor()
{
    //TODO
    delete huffmanTable;
    delete tree;
}

template <int treeOrder>
void InventoryCompressor<treeOrder>::buildHuffman()
{
    //TODO
    xMap<char, int> freqMap([](char& c, int size) { return int(c) % size; });
    
    for (int i = 0; i < invManager->size(); i++) {
        string productStr = productToString(
            invManager->getProductAttributes(i),
            invManager->getProductName(i)
        );
        
        for (char c : productStr) {
            if (freqMap.containsKey(c)) {
                freqMap.put(c, freqMap.get(c) + 1);
            } else {
                freqMap.put(c, 1);
            }
        }
    }
    
    DLinkedList<char> keys = freqMap.keys();
    XArrayList<char> sortedKeys;
    
    for (char key : keys) {
        sortedKeys.add(key);
    }
    
    for (int i = 0; i < sortedKeys.size() - 1; i++) {
        for (int j = 0; j < sortedKeys.size() - i - 1; j++) {
            if (sortedKeys.get(j) > sortedKeys.get(j + 1)) {
                char temp = sortedKeys.get(j);
                sortedKeys.get(j) = sortedKeys.get(j + 1);
                sortedKeys.get(j + 1) = temp;
            }
        }
    }
    
    XArrayList<pair<char, int>> symbolsFreqs;
    
    for (int i = 0; i < sortedKeys.size(); i++) {
        char key = sortedKeys.get(i);
        symbolsFreqs.add(make_pair(key, freqMap.get(key)));
    }
    
    tree->build(symbolsFreqs);
    
    huffmanTable->clear();
    tree->generateCodes(*huffmanTable);
}

template <int treeOrder>
void InventoryCompressor<treeOrder>::printHuffmanTable() {
    DLinkedList<char> keys = huffmanTable->keys();
    for (char ch : keys) {
        std::cout << "'" << ch << "' : " << huffmanTable->get(ch) << std::endl;
    }
}

template <int treeOrder>
std::string InventoryCompressor<treeOrder>::productToString(const List1D<InventoryAttribute> &attributes, const std::string &name)
{
    //TODO
    stringstream ss;
    ss << fixed << setprecision(6);
    ss << name << ":";
    
    if (attributes.size() > 0) {
        ss << "(";
        
        for (int i = 0; i < attributes.size(); i++) {
            InventoryAttribute attr = attributes.get(i);
            ss << attr.name << ": " << attr.value;
            
            if (i < attributes.size() - 1) {
                ss << "), (";
            }
        }
        
        ss << ")";
    }
    
    return ss.str();
}

template <int treeOrder>
std::string InventoryCompressor<treeOrder>::encodeHuffman(const List1D<InventoryAttribute> &attributes, const std::string &name)
{
    //TODO
    string productStr = productToString(attributes, name);
    string encoded;
    
    for (char c : productStr) {
        if (huffmanTable->containsKey(c)) {
            encoded += huffmanTable->get(c);
        } else {
            throw std::runtime_error("key (" + string(1, c) + ") is not found");
        }
    }
    
    return encoded;
}

template <int treeOrder>
std::string InventoryCompressor<treeOrder>::decodeHuffman(const std::string &huffmanCode, List1D<InventoryAttribute> &attributesOutput, std::string &nameOutput)
{
    //TODO
    attributesOutput = List1D<InventoryAttribute>();
    nameOutput = "";
    string decodedString = tree->decode(huffmanCode);
    
    if (decodedString.empty()) {
        return "";
    }
    
    size_t nameEndPos = decodedString.find(":");
    if (nameEndPos == string::npos) {
        return decodedString;
    }
    
    nameOutput = decodedString.substr(0, nameEndPos);
    
    size_t pos = nameEndPos + 2; 
    
    while (pos < decodedString.length()) {
        if (decodedString[pos] == '(') {
            pos++;
        }
        
        size_t attrNameEndPos = decodedString.find(':', pos);
        if (attrNameEndPos == string::npos) break;
        
        string attrName = decodedString.substr(pos, attrNameEndPos - pos);
        
        size_t attrValueEndPos = decodedString.find(')', attrNameEndPos);
        if (attrValueEndPos == string::npos) break;
        
        string attrValueStr = decodedString.substr(attrNameEndPos + 1, attrValueEndPos - attrNameEndPos - 1);
        double attrValue = stod(attrValueStr);
        
        attributesOutput.add(InventoryAttribute(attrName, attrValue));
        
        pos = attrValueEndPos + 1;
        
        if (pos + 2 < decodedString.length() && decodedString.substr(pos, 2) == ", ") {
            pos += 2;
        }
    }
    
    return decodedString;
}