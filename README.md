# Snake

1.游戏的实现思路
在test.c文件中实现整个的游戏逻辑（比如实现贪吃蛇要考虑食物，蛇的长度，蛇的死亡等等情况），及其游戏的使用
在snake.h中实现蛇身节点类型，贪吃蛇结构体的创建，及其游戏中要构建函数的声明
在sanke.c中实现函数的功能，以及地图的创建，这是整个项目的核心，不过又text.c及snake.c提供的框架只需要完成函数的功能即可

2.实现流程
[图片]





3.
所用函数mode命令修改长宽，title修改控制台名字（利用system函数实现）加stdlib.h

加system("pause")暂停程序来看效果（getchar也行）

控制台屏幕上的坐标COORD结构体(表示坐标)      要包含windows.h

GetStdHandle获取标准输入,输出,错误设备的句柄（然后就可以操作控制台），返回HANDLE用变量接收并赋值为空指针

GetConsoleCursorInfo   检索有关指定控制台屏幕缓冲区的光标⼤⼩和可⻅性的信息 。 
它的第一个参数是获取的指针，第二个参数是指向 CONSOLE_CURSOR_INFO 结构的指针，该结构接收有关控制台游标的信息。
CONSOLE_CURSOR_INFO 
这个结构体，包含有关控制台光标的信息，可以修改

SetConsoleCursorInfo设置光标的信息，参数和GetConsoleCursorInfo一样

SetConsoleCursorPosition    
设置指定控制台屏幕缓冲区中的光标位置，我们将想要设置的坐标信息放在COORD类型的pos中，调 
⽤SetConsoleCursorPosition函数将光标位置设置到指定的位置。 
一次一次使用很麻烦，直接封装一个函数

GetAsyncKeyState    获取按键情况
将键盘上每个键的虚拟键值传递给函数，函数通过返回值来分辨按键的状态。 



4.绘制地图


宽字符
[图片]
[图片]

<locale.h>本地化 
<locale.h>提供的函数⽤于控制C标准库中对于不同的地区会产⽣不⼀样⾏为的部分
[图片]

setlocale函数 
setlocale 函数⽤于修改当前地区，可以针对⼀个类项修改，也可以针对所有类项。



宽字符的打印
[图片]


普通字符的长宽
[图片]

