#include<iostream>
#include<vector>
#include<string>
#include<windows.h>
using namespace std;

class typewriter{
    vector<unsigned char> typedata;
    vector<unsigned char> typedata2;
    struct Node{
        unsigned char vk[3];
        unsigned char count;
    };
    static Node table[128]; 
    
    public:
        typewriter (){
            static bool initialized = false;
            if(!initialized){
                // Digits
                table['0'] = {{0x30},1};
                table['1'] = {{0x31},1};
                table['2'] = {{0x32},1};
                table['3'] = {{0x33},1};
                table['4'] = {{0x34},1};
                table['5'] = {{0x35},1};
                table['6'] = {{0x36},1};
                table['7'] = {{0x37},1};
                table['8'] = {{0x38},1};
                table['9'] = {{0x39},1};

                // Lowercase
                table['a'] = {{0x41},1};
                table['b'] = {{0x42},1};
                table['c'] = {{0x43},1};
                table['d'] = {{0x44},1};
                table['e'] = {{0x45},1};
                table['f'] = {{0x46},1};
                table['g'] = {{0x47},1};
                table['h'] = {{0x48},1};
                table['i'] = {{0x49},1};
                table['j'] = {{0x4A},1};
                table['k'] = {{0x4B},1};
                table['l'] = {{0x4C},1};
                table['m'] = {{0x4D},1};
                table['n'] = {{0x4E},1};
                table['o'] = {{0x4F},1};
                table['p'] = {{0x50},1};
                table['q'] = {{0x51},1};
                table['r'] = {{0x52},1};
                table['s'] = {{0x53},1};
                table['t'] = {{0x54},1};
                table['u'] = {{0x55},1};
                table['v'] = {{0x56},1};
                table['w'] = {{0x57},1};
                table['x'] = {{0x58},1};
                table['y'] = {{0x59},1};
                table['z'] = {{0x5A},1};

                // Symbols
                table[' '] = {{VK_SPACE},1};
                table['/'] = {{VK_OEM_2},1};
                table['*'] = {{VK_MULTIPLY},1};
                table['+'] = {{VK_ADD},1};
                table['-'] = {{VK_OEM_MINUS},1};
                table[';'] = {{VK_OEM_1},1};
                table['='] = {{VK_OEM_PLUS},1};
                table[','] = {{VK_OEM_COMMA},1};
                table['.'] = {{VK_OEM_PERIOD},1};
                table['`'] = {{VK_OEM_3},1};
                table['\\'] = {{VK_OEM_5},1};
                table['\''] = {{VK_OEM_7},1};
                table['['] = {{VK_OEM_4},1};
                table[']'] = {{VK_OEM_6},1};

                //uppercase letters:
                table['A'] = {{VK_CAPITAL,0x41,VK_CAPITAL},3};
                table['B'] = {{VK_CAPITAL,0x42,VK_CAPITAL},3};
                table['C'] = {{VK_CAPITAL,0x43,VK_CAPITAL},3};
                table['D'] = {{VK_CAPITAL,0x44,VK_CAPITAL},3};
                table['E'] = {{VK_CAPITAL,0x45,VK_CAPITAL},3};
                table['F'] = {{VK_CAPITAL,0x46,VK_CAPITAL},3};
                table['G'] = {{VK_CAPITAL,0x47,VK_CAPITAL},3};
                table['H'] = {{VK_CAPITAL,0x48,VK_CAPITAL},3};
                table['I'] = {{VK_CAPITAL,0x49,VK_CAPITAL},3};
                table['J'] = {{VK_CAPITAL,0x4A,VK_CAPITAL},3};
                table['K'] = {{VK_CAPITAL,0x4B,VK_CAPITAL},3};
                table['L'] = {{VK_CAPITAL,0x4C,VK_CAPITAL},3};
                table['M'] = {{VK_CAPITAL,0x4D,VK_CAPITAL},3};
                table['N'] = {{VK_CAPITAL,0x4E,VK_CAPITAL},3};
                table['O'] = {{VK_CAPITAL,0x4F,VK_CAPITAL},3};
                table['P'] = {{VK_CAPITAL,0x50,VK_CAPITAL},3};
                table['Q'] = {{VK_CAPITAL,0x51,VK_CAPITAL},3};
                table['R'] = {{VK_CAPITAL,0x52,VK_CAPITAL},3};
                table['S'] = {{VK_CAPITAL,0x53,VK_CAPITAL},3};
                table['T'] = {{VK_CAPITAL,0x54,VK_CAPITAL},3};
                table['U'] = {{VK_CAPITAL,0x55,VK_CAPITAL},3};
                table['V'] = {{VK_CAPITAL,0x56,VK_CAPITAL},3};
                table['W'] = {{VK_CAPITAL,0x57,VK_CAPITAL},3};
                table['X'] = {{VK_CAPITAL,0x58,VK_CAPITAL},3};
                table['Y'] = {{VK_CAPITAL,0x59,VK_CAPITAL},3};
                table['Z'] = {{VK_CAPITAL,0x5A,VK_CAPITAL},3};

                //For shifted symbols:
                table[')'] = {{VK_LSHIFT,0x30},2};
                table['!'] = {{VK_LSHIFT,0x31},2};
                table['@'] = {{VK_LSHIFT,0x32},2};
                table['#'] = {{VK_LSHIFT,0x33},2};
                table['$'] = {{VK_LSHIFT,0x34},2};
                table['%'] = {{VK_LSHIFT,0x35},2};
                table['^'] = {{VK_LSHIFT,0x36},2};
                table['&'] = {{VK_LSHIFT,0x37},2};
                table['('] = {{VK_LSHIFT,0x39},2};
                table['~'] = {{VK_LSHIFT,VK_OEM_3},2};
                table['_'] = {{VK_LSHIFT,VK_OEM_MINUS},2};
                table['{'] = {{VK_LSHIFT,VK_OEM_4},2};
                table['}'] = {{VK_LSHIFT,VK_OEM_6},2};
                table['|'] = {{VK_LSHIFT,VK_OEM_5},2};
                table[':'] = {{VK_LSHIFT,VK_OEM_1},2};
                table['"'] = {{VK_LSHIFT,VK_OEM_7},2};
                table['<'] = {{VK_LSHIFT,VK_OEM_COMMA},2};
                table['>'] = {{VK_LSHIFT,VK_OEM_PERIOD},2};
                table['?'] = {{VK_LSHIFT,VK_OEM_2},2};
                initialized = true;
            }
        }
        void typewriterchar(string str,int pos_x,int pos_y,int rest);
        void getVKcodedata(string,vector<unsigned char> &);
};

void typewriter::typewriterchar(string str, int pos_x, int pos_y, int rest){
    typedata.clear();
    typedata2.clear();

    for (char ch : str){
        const Node &node = table[(unsigned char)ch];

        for (int j = 0; j < node.count; j++)
        {
            typedata.push_back(node.vk[j]);
            typedata2.push_back(node.count);
        }
    }

    SetCursorPos(pos_x, pos_y);
    Sleep(rest);

    mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);
    Sleep(rest);
    mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);

    for (size_t i = 0; i < typedata.size(); i++){
        if (typedata2[i] == 2 && typedata[i] != VK_LSHIFT){
            keybd_event(VK_LSHIFT, 0, 0, 0);
            Sleep(rest / 3);

            keybd_event(typedata[i], 0, 0, 0);
            Sleep(rest / 3);

            keybd_event(typedata[i], 0, KEYEVENTF_KEYUP, 0);
            Sleep(rest / 3);

            keybd_event(VK_LSHIFT, 0, KEYEVENTF_KEYUP, 0);
            Sleep(rest / 3);
        }
        else if (typedata2[i] == 3){
            keybd_event(typedata[i], 0, 0, 0);
            Sleep(rest / 4);

            keybd_event(typedata[i], 0, KEYEVENTF_KEYUP, 0);
            Sleep(rest / 4);
        }
        else{
            Sleep(rest);

            keybd_event(typedata[i], 0, 0, 0);
            Sleep(rest);

            keybd_event(typedata[i], 0, KEYEVENTF_KEYUP, 0);
            Sleep(rest);
        }
    }
}

void typewriter::getVKcodedata(string str, vector<unsigned char> &vec){
    typedata.clear();
    vec.clear();

    for (char ch : str){
        const Node &node = table[(unsigned char)ch];

        for (int j = 0; j < node.count; j++){
            vec.push_back(node.vk[j]);
        }
    }
}

typewriter::Node typewriter::table[128];

int main(){
    typewriter ty;
    ty.typewriterchar("Hlo My Name Is Gagan. How Are You?",400,400,100);

    return 0;
}
