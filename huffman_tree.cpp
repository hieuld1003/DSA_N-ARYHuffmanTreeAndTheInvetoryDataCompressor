#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <string>

// Tree Binary
class HuffmanTree {
public:
    struct Node {
        char ch;
        int freq;
        Node* left;
        Node* right;

        Node(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
        Node(Node* l, Node* r) : ch('\0'), freq(l->freq + r->freq), left(l), right(r) {}
    };

    HuffmanTree() : root(nullptr) {}
    ~HuffmanTree() { clear(root); }

    void build(const std::vector<std::pair<char, int>>& freqs) {
        auto cmp = [](Node* a, Node* b) { return a->freq > b->freq; };
        std::priority_queue<Node*, std::vector<Node*>, decltype(cmp)> pq(cmp);

        // TODO: Build the Huffman tree from the frequency data.
        // 1. Create a min-heap to store nodes based on frequency.
        // 2. Add each character and its frequency as a leaf node into the heap.
        // 3. Combine the two nodes with the smallest frequencies into a new parent node.
        // 4. Repeat until there's only one node left, which becomes the root of the Huffman tree.

        for (const auto& [ch, freq] : freqs) {
            pq.push(new Node(ch, freq));
        }
        
        while (pq.size() > 1) {
            Node* left = pq.top(); pq.pop();
            Node* right = pq.top(); pq.pop();
            pq.push(new Node(left, right));
        }
        
        if (!pq.empty()) {
            root = pq.top();
        }
    }

    void generateCodes(std::map<char, std::string>& table) {
        dfs(root, "", table);
    }

    std::string decode(const std::string& huffmanCode) {
        std::string result;
        Node* node = root;

        // TODO: Decode the Huffman coded string into the original message.
        // 1. Start at the root node.
        // 2. For each bit in the Huffman code, move left for '0' and right for '1'.
        // 3. When a leaf node is reached, add the character to the result.
        // 4. Reset to the root for the next character and continue until the full string is decoded.

        for (char bit : huffmanCode) {
            if (bit == '0') {
                node = node->left;
            } else if (bit == '1') {
                node = node->right;
            }
 
            if (node && !node->left && !node->right) {
                result += node->ch;
                node = root;
            }
        }
        
        return result;
    }

private:
    Node* root;

    void dfs(Node* node, const std::string& path, std::map<char, std::string>& table) {
        if (!node) return;

        // TODO: Generate Huffman codes by traversing the tree.
        // 1. Recursively traverse the tree starting from the root.
        // 2. For each left child, add '0' to the current code, for right child, add '1'.
        // 3. When a leaf node is reached, add the character and its code to the table.

        if (!node->left && !node->right && node->ch != '\0') {
            table[node->ch] = path;
            return;
        }

        dfs(node->left, path + "0", table);
        dfs(node->right, path + "1", table);
    }

    void clear(Node* node) {
        if (!node) return;
        // TODO: Recursively delete all nodes in the tree to free memory.
        // 1. If the node is nullptr, return.
        // 2. Recursively clear the left and right children.
        // 3. Delete the current node after its children have been cleared.

        clear(node->left);
        clear(node->right);
        delete node;
    }
};
/* result
Huffman Codes:
A: 1100
B: 1101
C: 100
D: 101
E: 111
F: 0
Encoded: 01100100111
Decoded: FACE
*/
int main() {
    std::vector<std::pair<char, int>> freqs = {
        {'A', 5}, {'B', 9}, {'C', 12}, {'D', 13}, {'E', 16}, {'F', 45}
    };

    HuffmanTree tree;
    tree.build(freqs);

    std::map<char, std::string> table;
    tree.generateCodes(table);

    std::cout << "Huffman Codes:\n";
    for (auto& [c, code] : table) {
        std::cout << c << ": " << code << "\n";
    }

    std::string text = "FACE";
    std::string encoded;
    for (char c : text) encoded += table[c];

    std::cout << "Encoded: " << encoded << "\n";

    std::string decoded = tree.decode(encoded);
    std::cout << "Decoded: " << decoded << "\n";

    return 0;
}