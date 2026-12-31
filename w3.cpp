#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <map>
#include <algorithm>
#include <vector>
#include <iomanip>

class Account {
public:
    unsigned int ID;
    char gender;
    unsigned long long phone;
    Account *LChild;
    Account *RChild;

    friend std::ostream& operator<<(std::ostream& os, const Account& acc) {
        return os << "[Node,ID="
            << std::setfill('0')
            << std::setw(6) << acc.ID
            << "(gender:" << acc.gender
            << ", phone:"
            << std::setw(10) << acc.phone
            << ")]";
    }

    friend std::ostream& operator<<(std::ostream& os, const Account *acc) {
        if (acc == nullptr) return os << "[Data not found]";

        return os << *acc;
    }
};

class BST {
public:
    Account *root = nullptr;
    std::size_t count = 0;
    std::vector<unsigned int> insert_history;

    ~BST() {
        clear();
    }

    bool insert(unsigned int ID,char gender,unsigned int phone) {
        insert_history.push_back(ID);
        Account **current = &root;

        while (*current != nullptr) {
            if (ID < (*current)->ID)
                current = &((*current)->LChild);
            else if (ID > (*current)->ID)
                current = &((*current)->RChild);
            else
                return false;
        }

        *current = new Account{
            ID, gender, phone, nullptr, nullptr
        };

        count++;
        return true;
    }

    Account *search(unsigned int ID) {
        Account *current = root;

        while (current != nullptr) {
            if (ID < current->ID)
                current = current->LChild;
            else if (ID > current->ID)
                current = current->RChild;
            else
                return current;
        }

        return nullptr;
    }

    bool remove(unsigned int ID) {
        Account **current = &root;

        while (*current != nullptr) {
            if (ID < (*current)->ID)
                current = &((*current)->LChild);
            else if (ID > (*current)->ID)
                current = &((*current)->RChild);
            else
                break;
        }

        if (*current == nullptr)
            return false;

        Account *target = *current;

        if (target->LChild == nullptr) {
            *current = target->RChild;
        }
        else if (target->RChild == nullptr) {
            *current = target->LChild;
        }
        else {
            // left sub-tree min
            Account **successor = &(target->RChild);

            while ((*successor)->LChild != nullptr)
                successor = &((*successor)->LChild);

            Account *temp = *successor;

            target->ID = temp->ID;
            target->gender = temp->gender;
            target->phone = temp->phone;

            *successor = temp->RChild;
            target = temp;
        }

        delete target;
        count--;

        return true;
    }

    // traversal
    void preorder(Account *node) {
        if (node == nullptr)
            return;

        std::cout << node->ID << " ";

        preorder(node->LChild);
        preorder(node->RChild);
    }

    void inorder(Account *node) {
        if (node == nullptr)
            return;

        inorder(node->LChild);

        std::cout << node->ID << " ";

        inorder(node->RChild);
    }

    void postorder(Account *node) {
        if (node == nullptr)
            return;

        postorder(node->LChild);
        postorder(node->RChild);

        std::cout << node->ID << " ";
    }

    unsigned int depth(Account *node) {
        if (node == nullptr)
            return 0;

        return 1 + std::max(
            depth(node->LChild),
            depth(node->RChild)
        );
    }

    void write_data(Account *node, std::ofstream &ofs) {
        if (node == nullptr) return;

        // pre-order
        ofs << std::setfill('0')
            << std::setw(6) << node->ID << ","
            << node->gender << ","
            << std::setw(10) << node->phone << "\n";

        write_data(node->LChild, ofs);
        write_data(node->RChild, ofs);
    }

    bool save(const std::string &filename) {
        std::ofstream ofs(filename);

        if (!ofs.is_open()) return false;

        ofs << "ID,gender,phone\n";
        write_data(root, ofs);

        ofs.close();
        return !ofs.fail();
    }

    void clear_node(Account *node) {
        if (node == nullptr) return;

        clear_node(node->LChild);
        clear_node(node->RChild);

        delete node;
    }

    void clear() {
        clear_node(root);

        root = nullptr;
        count = 0;
        insert_history.clear();
    }
};

std::map<std::string, std::size_t> col_map = {
    {"ID", 0},
    {"gender", 1},
    {"phone", 2},
};

// split()
std::vector<std::string> split(const std::string& str, char delimiter) {
    std::vector<std::string> result;
    std::stringstream ss(str);
    std::string token;
    while (std::getline(ss, token, delimiter)) {
        result.push_back(token);
    }
    return result;
}
// split() source: https://shengyu7697.github.io/cpp-string-split/

unsigned int str2int(const std::string& str) {
    unsigned int num = 0;
    for(std::size_t i = 0; i <  str.length(); i++) {
        num *= 10;
        num += str[i] - '0';
    }
    return num;
}

bool load_data(const std::string& path, BST &acc_bst) {
    std::ifstream ifs(path);

    std::cout << "[info]reading " << path << "...." << std::endl;

    if(!ifs.is_open()) {
        std::cerr << "[error] failed to open file\n";
        return false;
    }

    std::cout << "[info]opened " << path << std::endl;

    std::string line;
    std::size_t line_cnt = 0;

    std::cout << "[info]reading rows" << std::endl;
    std::cout << "[";
    while(std::getline(ifs, line)) {
        std::vector<std::string> result = split(line, ',');
        if(line_cnt != 0) {
            if(
                acc_bst.insert(
                    str2int(result[col_map["ID"]]),
                    result[col_map["gender"]][0],
                    str2int(result[col_map["phone"]])
                )
            ) {
                std::cout << "#";
            } else {
                std::cout << "[error]loading #" << line_cnt << std::endl;
                std::cout << "[info]please re-gen " << path << std::endl;
                return false;
            }
        }
        line_cnt++;
    }
    std::cout << "]" << std::endl;
    std::cout << "[success]data loaded, size:" << acc_bst.count << std::endl;

    bool success = ifs.eof() && !ifs.bad();

    ifs.close();

    return success;
}

int main() {
    BST *acc_bst = new BST();

    // part: 1
    std::cout << "########### Part 1 ###########" << std::endl;

    if(!load_data("./input1.csv", *acc_bst)) return 1;

    std::cout << "LVR:";
    acc_bst->inorder(acc_bst->root);
    std::cout << std::endl << "VLR:";
    acc_bst->preorder(acc_bst->root);
    std::cout << std::endl;

    /*
    再接著執行以下5次的搜尋與輸出，分別為：
        搜尋第6次Insert的ID、
        ID=657535(可能為不存在)、
        第2次、第9次Insert的ID 、
        及ID=031570 (可能為不存在)
    的搜尋結果，每次搜尋皆須輸出搜尋結果(Node的完整內容，而非僅輸出ID值，或輸出資料不存在)
    */

    std::cout << "[第6次Insert的ID]search result:" << std::endl << acc_bst->search(acc_bst->insert_history[5]) << std::endl;
    std::cout << "[ID=657535]search result: " << std::endl << acc_bst->search(657535) << std::endl;
    std::cout << "[第2次Insert的ID]search result:" << std::endl << acc_bst->search(acc_bst->insert_history[1]) << std::endl;
    std::cout << "[第9次Insert的ID]search result:" << std::endl << acc_bst->search(acc_bst->insert_history[8]) << std::endl;
    std::cout << "[ID=031570]search result:" << std::endl << acc_bst->search(31570) << std::endl;

    /* 
    計算目前Tree的高度(深度)，輸出高度的值。
    接著將Tree的內容寫回磁碟第一輸出資料檔(檔名請自訂)，
    並刪除整個Binary Search Tree，程式第一階段結束。
    */

    unsigned int p1_depth = acc_bst->depth(acc_bst->root);
    std::cout << "BST Depth: " << p1_depth << std::endl;
    if(!acc_bst->save("./output1.csv")) {
        std::cout << "[error] failed to save tree" << std::endl;
    }
    std::cout << "[success] data saved" << std::endl;
    
    delete acc_bst;
    std::cout << "########### Part 1 completed ###########" << std::endl;

    // Part 2
    /*
    再次從磁碟的第一輸出資料檔做為讀入檔，一一讀取既有的12筆資
    料，並讓這12筆資料依帳戶ID值及Binary Search Tree規則建立，並
    記住每一筆資料的ID值，輸出LVR、VLR結果 (用以確定唯一的二元樹
    結構)同時再次計算現在Tree的高度( 比較現在Tree的高度與前面關閉程式前的
    高度)，注意：如果第一階段寫出資料是依ID序寫出，這次建立的BST將變成斜樹
    */

    std::cout << "########### Part 2 ###########" << std::endl;

    acc_bst = new BST();
    if (!load_data("./output1.csv", *acc_bst)) return 1;

    std::cout << "LVR:";
    acc_bst->inorder(acc_bst->root);
    std::cout << std::endl << "VLR:";
    acc_bst->preorder(acc_bst->root);
    std::cout << std::endl;

    unsigned int p2_depth = acc_bst->depth(acc_bst->root);
    std::cout << "part 1 depth:" << p1_depth << ", part 2 depth:" << p2_depth << std::endl;

    if(!load_data("./input2.csv", *acc_bst)) return 1;


    std::cout << "LVR:";
    acc_bst->inorder(acc_bst->root);
    std::cout << std::endl << "VLR:";
    acc_bst->preorder(acc_bst->root);
    std::cout << std::endl;


    /*
    再繼續執行以下5次的搜尋與輸出，分別搜尋：第17次(第二輸入檔
    的第5筆)產生的ID、ID=649980 (可能為不存在) 、第20次(比照類推)、第
    24次(比照類推)產生的ID 、及ID=248966 (可能為不存在)的搜尋結果，
    每次搜尋皆須輸出搜尋結果(Node內容或不存在) 。
    */

    std::cout << "[第17次Insert的ID]search result:" << std::endl << acc_bst->search(acc_bst->insert_history[16]) << std::endl;
    std::cout << "[ID=649980]search result: " << std::endl << acc_bst->search(649980) << std::endl;
    std::cout << "[第20次Insert的ID]search result:" << std::endl << acc_bst->search(acc_bst->insert_history[19]) << std::endl;
    std::cout << "[第24次Insert的ID]search result:" << std::endl << acc_bst->search(acc_bst->insert_history[23]) << std::endl;
    std::cout << "[ID=248966]search result:" << std::endl << acc_bst->search(248966) << std::endl;

    p2_depth = acc_bst->depth(acc_bst->root);
    std::cout << "BST Depth: " << p2_depth << std::endl;
    if(!acc_bst->save("./output2.csv")) {
        std::cout << "[error] failed to save tree" << std::endl;
    }
    std::cout << "[success] data saved" << std::endl;
    
    delete acc_bst;
    std::cout << "########### Part 2 completed ###########" << std::endl;

    // part 3
    /*
        再次從磁碟第二輸出資料檔一一讀取既有的24筆資料，並讓這24
    筆資料依帳戶ID值及Binary Search Tree規則建立，並記住每一筆
    資料的ID值，輸出LVR、VLR結果 (用以確定唯一的二元樹結構)
    同時再次計算現在Tree的高度( 比較現在Tree的高度與前面關閉程
    式前的高度)
    */

    std::cout << "########### Part 3 ###########" << std::endl;

    acc_bst = new BST();
    if(!load_data("./output2.csv", *acc_bst)) return 1;

    std::cout << "LVR:";
    acc_bst->inorder(acc_bst->root);
    std::cout << std::endl << "VLR:";
    acc_bst->preorder(acc_bst->root);
    std::cout << std::endl;

    unsigned int p3_depth = acc_bst->depth(acc_bst->root);
    std::cout << "part 1 depth:" << p1_depth << ", part 2 depth:" << p2_depth << ", part 3 depth:" << p3_depth << std::endl;

    delete acc_bst;
    std::cout << "########### Part 3 completed ###########" << std::endl;

    return 0;
}