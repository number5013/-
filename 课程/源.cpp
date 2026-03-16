#include<iostream>
#include<string>
#include<cstdlib>
#include<time.h>
#include<iomanip>
using namespace std;
struct Card{
    string aname;
    string apwd;//密码
    int astatus;//上机状态
    time_t tstart;//开卡时间
    time_t tend;//卡的截止时间
    float ftu=0;//累计金额
    time_t tlast;//最后使用时间
    int nuc=0;//使用次数
    float bal;//余额
    int ndel;//删除状态机，0为未删除

};
Card ncard[50];//定义全局变量储存卡信息
int ncount = 0;//有几张卡
int mulu();//各菜单项调用函数
int start();//表示层函数
void add();//添加卡函数,后续计划添加判定是否有重复卡号的功能
void query();//查询函数
void queryCard(string y);//根据卡号查询卡函数
void addcard(Card a);//保存卡信息函数
int main() {
    cout << "欢迎进入计费管理系统！" << endl;
    while (1) {
        int x = start();
        int y = x - '0';
        switch (y) {
        case 1:
            cout << "添加卡" << endl;
            add();//调用添加卡函数
            break;
        case 2:
            cout << "查询卡" << endl;
            query();//调用查询函数
            break;
        case 3:
            cout << "上机" << endl;
            break;
        case 4:
            cout << "下机" << endl;
            break;
        case 5:
            cout << "充值" << endl;
            break;
        case 6:
            cout << "退费" << endl;
            break;
        case 7:
            cout << "查询统计" << endl;
            break;
        case 8:
            cout << "注销卡" << endl;
            break;
        }
        //后续会接入其他函数模块
        if (y == 0)break;//为0则退出系统，跳出循环
    }
    cout << "系统已退出";
    return 0;
}
int start() {
    cout << endl;
    cout << "~~~~~~~~~~菜单~~~~~~~~~~" << endl;
    cout << "1:添加卡" << endl;
    cout << "2:查询卡" << endl;
    cout << "3:上机" << endl;
    cout << "4:下机" << endl;
    cout << "5:充值" << endl;
    cout << "6:退费" << endl;
    cout << "7:查询统计" << endl;
    cout << "8:注销卡" << endl;
    cout << "0:退出系统" << endl;
    cout << "请选择菜单项编号（0～8）。" << endl;
    int x = mulu();
    return x;
}
int mulu() {

    while (1) {
        string x;
        cin >> x;
        if (x.size() <= 1) {
            if (x[0] >= '0' && x[0] <= '8')return x[0];
            cout << "您输入的菜单编号有误，请重新输入" << endl;
        }
        else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "您输入的菜单编号有误，请重新输入" << endl;
        }
    }
}
void add() {
    Card card;
    cout << "请输入1~18位卡号"<<endl;
    int yes = 1;
    while (1) {
        yes = 1; string x; cin >> x;
        if (x.size() > 8) {
            yes = 0;
        }
        
        if (yes == 0)cout << "格式有误，请重新输入" << endl;
        else {
            card.aname= x;
            break;
        }
    }
    cout << "请输入1~8位密码，可包含数字、字母和字符"<<endl;
    while (1) {
        yes = 1; string x; cin >> x;
        if (x.size() > 8) {
            yes = 0;
        }
        if (yes == 0)cout << "格式有误，请重新输入" << endl;
        else {
            card.apwd = x;
            break;
        }
    }
    cout << "请输入开卡金额,必须为整数"<<endl;
    while (1) {
        yes = 1; string x; cin >> x;
        for (int i = 0; i < x.size(); i++) {
            if (x[i] < '0' || x[i]>'9')yes = 0;
        }
        if (x[0] == '0')yes = 0;
        if (yes == 0)cout << "格式有误，请重新输入" << endl;
        else {
            int sum=0; int wei=0,a=0;
            for (int i = x.size()-1; i >= 0; i--) {
                a = x[i] - '0'; a = a * pow(10, wei); wei++; sum += a;
            }
            card.bal = sum;
            break;
        }
    }
    addcard(card);
}
void addcard(Card a) {
    ncard[ncount].aname = a.aname;
    ncard[ncount].apwd= a.apwd;
    ncard[ncount].bal = a.bal;
    cout <<"~~~~~添加的卡信息如下~~~~~"<<endl;
    cout << "卡号:" << ncard[ncount].aname<<endl;
    cout << "密码:" << ncard[ncount].apwd << endl;
    cout << "开卡金额:"<<fixed<<setprecision(1) << ncard[ncount].bal << endl;
    ncount++;
}
void query() {
    string y; string z;
    cout << "请输入卡号" << endl;
    int yes;
    while (1) {
        yes = 1; string x; cin >> x;
        if (x.size()>18) {
            yes = 0;
        }
        
        if (yes == 0)cout << "格式有误，请重新输入" << endl;
        else {
            y = x; cout << "开始查询" << endl;
            break;
        }
    }
    queryCard(y);//根据卡号查询
}
void queryCard(string y) {
    int yes = 0,num;
    for (int i = 0; i <= ncount; i++) {
        if (ncard[i].aname == y) {
            yes = 1;num=i; break;
        }
    }
    if (yes == 0)cout << "未找到对应的卡号"<<endl;
    else {
        cout << "卡号:" << ncard[num].aname << endl;
        cout << "状态:未上机"<<endl;//lazy，等有了上机功能再弄
        cout << "余额:" << fixed << setprecision(1) << ncard[num].bal << endl;
        cout << "累计使用:" << fixed << setprecision(1) << ncard[num].ftu << endl;
        cout << "使用次数:" << ncard[num].nuc << endl;
        //cout << "上次使用时间" << ncard[num].tlast;
    }
    
}