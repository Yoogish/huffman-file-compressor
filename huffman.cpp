#include <iostream>
#include <queue>
#include <unordered_map>
#include <fstream>
#include <string>

using namespace std;

struct Node {
    char ch;
    int freq;
    Node *left, *right;

    Node(char c, int f) {
        ch = c;
        freq = f;
        left = right = nullptr;
    }
};

struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq;
    }
};

void generateCodes(Node* root,
                   string code,
                   unordered_map<char,string>& codes)
{
    if(!root) return;

    if(!root->left && !root->right)
        codes[root->ch] = code;

    generateCodes(root->left, code + "0", codes);
    generateCodes(root->right, code + "1", codes);
}

Node* buildTree(unordered_map<char,int>& freq)
{
    priority_queue<Node*, vector<Node*>, Compare> pq;

    for(auto p : freq)
        pq.push(new Node(p.first, p.second));

    while(pq.size() > 1)
    {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();

        Node* merged =
            new Node('$', left->freq + right->freq);

        merged->left = left;
        merged->right = right;

        pq.push(merged);
    }

    return pq.top();
}
void decodeText(Node* root,
                const string& encoded,
                const string& outputFile)
{
    ofstream output(outputFile);

    Node* current = root;

    for(char bit : encoded)
    {
        if(bit == '0')
            current = current->left;
        else
            current = current->right;

        if(!current->left && !current->right)
        {
            output << current->ch;
            current = root;
        }
    }

    output.close();
}
int main()
{
    ifstream input("sample.txt");

    string text(
        (istreambuf_iterator<char>(input)),
        istreambuf_iterator<char>()
    );

    input.close();

    unordered_map<char,int> freq;

    for(char c : text)
        freq[c]++;

    Node* root = buildTree(freq);

    unordered_map<char,string> codes;

    generateCodes(root, "", codes);

    string encoded = "";

    for(char c : text)
        encoded += codes[c];

    ofstream compressed("compressed.txt");
    compressed << encoded;
    compressed.close();

    decodeText(root,
               encoded,
               "recovered.txt");

    cout << "\nCharacter Codes\n";

    for(auto p : codes)
    {
        if(p.first == '\n')
            cout << "\\n"
                 << " : "
                 << p.second
                 << endl;
        else
            cout << p.first
                 << " : "
                 << p.second
                 << endl;
    }

    cout << "\nOriginal Length : "
         << text.size()*8
         << " bits\n";

    cout << "Encoded Length : "
         << encoded.size()
         << " bits\n";

    ifstream recovered("recovered.txt");

    string recoveredText(
        (istreambuf_iterator<char>(recovered)),
        istreambuf_iterator<char>()
    );

    recovered.close();

    if(recoveredText == text)
        cout << "\nDecompression Successful\n";
    else
        cout << "\nDecompression Failed\n";

    return 0;
}