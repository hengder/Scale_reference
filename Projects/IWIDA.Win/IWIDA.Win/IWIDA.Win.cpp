// IWIDA.Win.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

// 快速格式化代码
// Ctrl + k Ctrl + d

#include <iostream>
//#include "easyflash.h"
//#include "serial_buffer_control.h"
//#include "ascii_pro.h"
#include "ringbuffer.h"
#include "queue.h"
#include "ad_values.h"
#include "handler_values.h"
using namespace std;

uint8_t values[10];

RingBuffer_u8 rb;

int RingBuffer_Test()
{
    std::cout << sizeof(values) << endl;
    Rb_Init_u8(&rb, values, 10);

    std::cout << Rb_GetCount_u8(&rb) << endl;

    Rb_Push_u8(&rb, 0x1);

    Rb_Push_u8(&rb, 2);
    Rb_Push_u8(&rb, 0x3);

    Rb_Push_u8(&rb, 4);
    Rb_Push_u8(&rb, 0x5);

    Rb_Push_u8(&rb, 6);
    Rb_Push_u8(&rb, 0x7);

    Rb_Push_u8(&rb, 0x8);


    Rb_Push_u8(&rb, 0x9);

    Rb_Push_u8(&rb, 10);
    Rb_Push_u8(&rb, 11);

    Rb_Push_u8(&rb, 12);
    Rb_Push_u8(&rb, 13);
    Rb_Push_u8(&rb, 14);

    std::cout << Rb_GetCount_u8(&rb) << std::endl;

    cout << Rb_Pop_u8(&rb) << endl;

    cout << Rb_Pop_u8(&rb) << endl;


    std::cout << Rb_GetCount_u8(&rb) << std::endl;

    return 1;
}

void Queue_Test()
{
    Queue_Init();
    cout << "是否为空" << endl;
    cout << (int)Queue_IsEmpty() << endl;
    cout << "是否满" << (int)Queue_IsFull() << endl;
    cout << "队列大小" << (int)Queue_Size() << endl;
    Queue_Push(1);
    Queue_Push(2);
    Queue_Push(3);
    Queue_Push(4);
    Queue_Push(5);
    Queue_Push(6);
    cout << "队列大小" << (int)Queue_Size() << endl;
    Queue_Push(7);
    Queue_Push(8);
    Queue_Push(9);
    //Queue_Push(10);
    cout << "队列大小" << (int)Queue_Size() << endl;
    cout << "是否为空" << (int)Queue_IsEmpty() << endl;
    cout << "是否满" << (int)Queue_IsFull() << endl;
    Queue_Push(11);
    cout << "队列大小" << (int)Queue_Size() << endl;
    cout << "是否为空" << (int)Queue_IsEmpty() << endl;
    cout << "是否满" << (int)Queue_IsFull() << endl;
    cout<<Queue_Pop()<<endl;
    cout << Queue_Pop() << endl;
    cout << Queue_Pop() << endl;
    cout << Queue_Pop() << endl;
    cout << Queue_Pop() << endl;
    cout << Queue_Pop() << endl;
    cout << Queue_Pop() << endl;
    cout << Queue_Pop() << endl;
    cout << Queue_Pop() << endl;
    cout << Queue_Pop() << endl;
    cout << Queue_Pop() << endl;
    cout << Queue_Pop() << endl;
}

void Value_Hanlder_Test()
{
    unsigned long mvValues[5] = { 0 }, meValues[5] = { 0 };
    cout << Handler_ZeroFull(500, 500, 10000, 9987, 10011) <<endl;

    mvValues[0] = 500;
    mvValues[1] = 10000;
    mvValues[3] = 500;
    mvValues[4] = 10000;
    meValues[0] = 500;
    meValues[1] = 9987;
    meValues[3] = 500;
    meValues[4] = 9987;
    cout << Handler_NLine(mvValues, meValues, 5, 10011) << endl;
}

int main()
{
    //Serial_Buff_Init();

    //Ascii_Restore_Cmd();

    //// 地址 命令 参数 \r\n
    //Serial_Write('0');
    ////Serial_Write('A');
    //Serial_Write(' ');
    //Serial_Write(' ');
    //Serial_Write('M');
    //Serial_Write('A');

    ///*Serial_Write(' ');
    //Serial_Write('1');*/
    //// 换行 0A \n
    //// 回车 0D \r
    //Serial_Write('\r');
    //Serial_Write('\n');

    //Serial_Write('0');
    ////Serial_Write('A');
    //Serial_Write(' ');
    //Serial_Write(' ');
    //Serial_Write('M');
    //Serial_Write('A');

    //Serial_Write(' ');
    //Serial_Write('4');
    //// 换行 0A \n
    //// 回车 0D \r
    //Serial_Write('\r');
    //Serial_Write('\n');

    //// 地址 命令 参数 \r\n
    //Serial_Write('0');
    ////Serial_Write('A');
    //Serial_Write(' ');
    //Serial_Write(' ');
    //Serial_Write('M');
    //Serial_Write('A');

    ///*Serial_Write(' ');
    //Serial_Write('1');*/
    //// 换行 0A \n
    //// 回车 0D \r
    //Serial_Write('\r');
    //Serial_Write('\n');

   
    //Queue_Test();

    Value_Hanlder_Test();

    std::cout << "Hello World!\n";
}

// 运行程序: Ctrl + F5 或调试 >“开始执行(不调试)”菜单
// 调试程序: F5 或调试 >“开始调试”菜单

// 入门使用技巧: 
//   1. 使用解决方案资源管理器窗口添加/管理文件
//   2. 使用团队资源管理器窗口连接到源代码管理
//   3. 使用输出窗口查看生成输出和其他消息
//   4. 使用错误列表窗口查看错误
//   5. 转到“项目”>“添加新项”以创建新的代码文件，或转到“项目”>“添加现有项”以将现有代码文件添加到项目
//   6. 将来，若要再次打开此项目，请转到“文件”>“打开”>“项目”并选择 .sln 文件
