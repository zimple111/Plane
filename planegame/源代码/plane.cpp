#include "plane.h"

// 引用 Windows Multimedia API
#pragma comment(lib,"Winmm.lib")

#define HEIGHT 1000  // 游戏画面尺寸
#define WIDTH 640
#define PI 3.1415926

//定义飞机的结构体
struct aircraft
{
    int x;
    int y;
    int width;
    int height;
    int speed;
    int life;
    int new_born_flg;
};
aircraft plane,plane_1, ufoa, ufob, ufoc, boss;

//向量的结构体
struct vector
{
    float x, y;
};

//三角形的结构体
struct triangle
{
    float ax, ay, bx, by, cx, cy;
};

//定义子弹的结构体, 组成链表
typedef struct bullet
{
    float x, y;
    float vx, vy;
    float width, height;
    int damage;//伤害
    int isExist;//判断子弹是否需要删除
    struct bullet* pnext;//指向下一个子弹节点的指针
}list;//给结构体起一个别名list,头结点可以表示列表的信息

list* plane_bullet_list = NULL; // 飞机1弹列表的头节点
list* ufob_bullet_list = NULL;  //UFOB的子弹列表的开头
list* ufoa_bullet_list = NULL;  //UFOA的子弹列表的开头
list* plane_1_bullet_list = NULL;//飞机2子弹列表头节点
list* boss_bullet_list_1 = NULL;//boss子弹1
list* boss_bullet_list_2 = NULL;//boss子弹2
list* boss_bullet_list_3 = NULL;//boss子弹3
list* boss_bullet_list_4 = NULL;//boss子弹4

//载入图片
IMAGE img_bk, img_fight_bk, img_plane, temp_img1,
temp_img2, img_boom, img_start, img_button, img_back,
img_ufoa, img_ufob, img_ufoc, img_textbox,
img_plane_bullet, img_ufoa_bullet, img_ufob_bullet, img_title,
img_plane_1, img_plane_1_bullet,
img_boss, img_boss_bk,temp_img3,img_warn,img_boss_life,img_boss_title,
img_boss_bullet_1,img_boss_bullet_2,img_boss_bullet_3,img_boss_bullet_4;

int PLANE_LIFE = 100;
int UFOA_LIFE = 1500;
int UFOB_LIFE = 150;
int UFOC_LIFE = 100;
int PLANE_1_LIFE = 150;
int number = 0;
int linelife = 520;
int BOSS_LIFE = 15000;

//按键输入的枚举列表
enum GAMEINPUT
{
    NOINPUT = 0X0,
    UPINPUT = 0X1,
    DOWNINPUT = 0X2,
    LEFTINPUT = 0X4,
    RIGHTINPUT = 0X8,
    FIREINPUT = 0X10
};

enum Begin
{
    Home,
    Start,
    Destination,
    Team,
    Back
};

enum Begin menu = Home;
int input = NOINPUT;//判断输入变量
int speed = 10;
int score = 0;//存储获得的分数
int game_over = 0;//当局结束标志

void dataInit();
void loadRes();
void drawAlpha(IMAGE* dstimg, int x, int y, IMAGE* srcimg);
void showAircraft(int number);
int choosePlane();
void showFightPicture();
void getInput();
void dealInput(int number);
void dealButton();
void ctrlFps(int start_time);
int Timer(int duration, int id);
void ufoaMove();
void ufobMove();
void ufocMove();
void bossMove();
void showBullet(int number);
void showBossbk();
void showBossandPlane(int number);
void showBossLife();
void clearAllBullet();
void showWarn();
void showBullet_boss(int number);
void showWin();
void showIntro();
void listPushBack(list** pplist, list* newNode);
list* creatPlaneBullet(float vx, float vy,int number);
list* creatUFOA_Bullet(float vx, float vy);
list* creatUFOB_Bullet(float vx, float vy);
list* creatBoss_Bullet_1(float vx, float vy);
list* creatBoss_Bullet_2(float vx, float vy);
list* creatBoss_Bullet_3(float vx, float vy);
void boss_bullet1();
void boss_bullet2();
void boss_bullet3();
void boss_bullet4();
void listChangeXY(list** pplist);
void listRemoveNode(list** pplist);

void aircraftReborn(aircraft* tmp, int life);
void aircraftLifeJudge();

//处理三角形相关函数
vector getVector(float x1, float y1, float x2, float y2);//生成向量
float crossProduct(vector a, vector b);//2个向量的叉乘
int isPointInTriangle(triangle tri, float x, float y);//判断点(x,y)是否在三角形内
triangle getPlaneTriangle(int number);//构建一个三角形，用于碰撞判断

//碰撞相关函数
void bulletHitPlane(list* bullet_list,int number);//判断UFO的子弹是否击中飞机
void bulletHitUFO(aircraft* tmp,int number);//判断飞机的子弹是否击中UFO
void ufoCrash(aircraft* tmp);//UFO是否与飞机碰撞
void ufosCrashJudge();//整个UFO是否与飞机碰撞

void showScore(int x, int y, int score);//显示分数
void showLife(int x, int y, int life);
void showBeginPicture();//开场界面
void showGameOver();//结束界面

//音乐相关函数
void playBgmMusic();
void playFightMusic();
void closeBgmMusic();
void closeFightMusic();
void playBoomMusic();
void playBoom2Music();
void playBoom3Music();
void playShootMusic();
void playBossMusic();
void playWarnMusic();

ExMessage msg = { 0 };
clock_t begin;
clock_t end;

int _tmain(int argc, _TCHAR* argv[])
{
 
    dataInit();//初始化所有飞机，设置飞机坐标
    initgraph(WIDTH, HEIGHT);// 创建绘图窗口
    loadRes();
    clock_t start_time;
    clock_t fight_begin_time;
    clock_t fight_end_time;
    playBgmMusic();
    showBeginPicture();
    number=choosePlane();
    closeBgmMusic();
    showFightPicture();
    playFightMusic();
    BeginBatchDraw();
    srand(time(NULL));
    fight_begin_time = clock();
    while (1)
    {
        ufoaMove();
        ufobMove();
        ufocMove();
        start_time = clock();
        getInput(); //获取输入
        dealInput(number);//调整飞机位置
        showAircraft(number);//显示飞机
        showBullet(number);
        putimage(0, 0, &temp_img2);
        showScore(500, 0, score);//显示分数
        aircraftLifeJudge();//飞机生存判断
        ufosCrashJudge();//飞机敌机碰撞判断
        ctrlFps(start_time);//控制Fps在60左右
        showLife(0, 800, number);//显示生命
        FlushBatchDraw();
        fight_end_time = clock();
        if (game_over)
            showGameOver();
        if (fight_end_time-fight_begin_time > 20000)
            break;         
    }
    closeFightMusic();
    showBossbk();
    playWarnMusic();
    showWarn();
    showBossbk();
    playBossMusic();
    //进入boss战
    begin = clock();
    while (1)
    {
        start_time = clock();
        bossMove();
        getInput(); //获取输入
        dealInput(number);//调整飞机位置
        showBossandPlane(number);
        showBossLife();
        showBullet_boss(number);
        putimage(0, 0, &temp_img3);
        showScore(500, 0, score);//显示分数
        aircraftLifeJudge();//飞机生存判断
        ctrlFps(start_time);//控制Fps在60左右
        showLife(0, 800, number);//显示生命
        FlushBatchDraw();
        if (game_over)
            showGameOver();
        if (boss.life < 0)
        {
            score += 5000;
            showWin();
        }       
    }
    _getch();
    EndBatchDraw();
    closegraph();
    return 0;
}

//飞机数据初始化
void dataInit()
{
    //VS 2010 不兼容C11，所以对结构体的整体赋值只能在变量初始化时
    plane.x = (WIDTH - plane.width) / 2;
    plane.y = 800;
    plane.width = 77;
    plane.height = 77;
    plane.speed = 8;
    plane.new_born_flg = 1;
    plane.life = PLANE_LIFE;

    plane_1.x= (WIDTH - plane.width) / 2;
    plane_1.y = 800;
    plane_1.width = 75; 
    plane_1.height = 88;
    plane_1.speed = 4;
    plane_1.new_born_flg = 1;
    plane_1.life = PLANE_1_LIFE;

    ufoa.x = (WIDTH - ufoa.width) / 2;
    ufoa.y = 400;
    ufoa.width = 400;
    ufoa.height = 278;
    ufoa.speed = 1;
    ufoa.new_born_flg = 1;
    ufoa.life = UFOA_LIFE;

    ufob.x = 100;
    ufob.y = 400;
    ufob.width = 112;
    ufob.height = 79;
    ufob.speed = 2;
    ufob.new_born_flg = 1;
    ufob.life = UFOB_LIFE;

    ufoc.x = 100;
    ufoc.y = 800;
    ufoc.width = 88;
    ufoc.height = 65;
    ufoc.speed = 8;
    ufoc.new_born_flg = 1;
    ufoc.life = UFOC_LIFE;

    boss.x = 46;
    boss.y = 0;
    boss.width = 548;
    boss.height = 402;
    boss.speed = 1;
    boss.new_born_flg = 1;
    boss.life = BOSS_LIFE;
    
}

//加载图片
void loadRes()
{
    loadimage(&img_bk, _T("res\\background.png"));
    loadimage(&img_fight_bk, _T("res\\fight_bk.png"));
    loadimage(&temp_img1, _T("res\\background.png"));
    loadimage(&img_boom, _T("res\\boom.png"));
    loadimage(&img_start, _T("res\\start.png"));
    loadimage(&img_title, _T("res\\title.png"));
    loadimage(&img_button, _T("res\\button.png"));
    loadimage(&img_textbox, _T("res\\textbox.png"));
    loadimage(&img_back, _T("res\\back.png"));
    loadimage(&temp_img2, _T("res\\fight_bk.png"));
    loadimage(&img_plane, _T("res\\plane.png"));
    loadimage(&img_plane_1,_T("res\\plane_1.png"));
    loadimage(&img_ufoa, _T("res\\ufoa.png"));
    loadimage(&img_ufob, _T("res\\ufob.png"));
    loadimage(&img_ufoc, _T("res\\ufoc.png"));
    loadimage(&img_plane_bullet, _T("res\\plane_bullet.png"),0,0,true);
    loadimage(&img_plane_1_bullet, _T("res\\plane_1_bullet.png"));
    loadimage(&img_ufoa_bullet, _T("res\\ufoa_bullet.png"));
    loadimage(&img_ufob_bullet, _T("res\\ufob_bullet.png"));
    loadimage(&img_boss, _T("res\\boss.png"));
    loadimage(&img_boss_bk, _T("res\\boss_bk.png"));
    loadimage(&temp_img3, _T("res\\boss_bk.png"));
    loadimage(&img_warn, _T("res\\warn.png"));
    loadimage(&img_boss_title, _T("res\\boss_title.png"));
    loadimage(&img_boss_life, _T("res\\boss_life.png"));
    loadimage(&img_boss_bullet_1, _T("res\\boss_bullet_1.png"));
    loadimage(&img_boss_bullet_2, _T("res\\boss_bullet_2.png"));
    loadimage(&img_boss_bullet_3, _T("res\\boss_bullet_3.png"));
    loadimage(&img_boss_bullet_4, _T("res\\boss_bullet_4.png"));    
}

// 根据透明度绘图
void drawAlpha(IMAGE* dstimg, int x, int y, IMAGE* srcimg)
{
    // 变量初始化
    DWORD* dst = GetImageBuffer(dstimg);
    DWORD* src = GetImageBuffer(srcimg);
    int src_width = srcimg->getwidth();
    int src_height = srcimg->getheight();
    int dst_width = (dstimg == NULL ? getwidth() : dstimg->getwidth());
    int dst_height = (dstimg == NULL ? getheight() : dstimg->getheight());

    // 计算贴图的实际长宽
    int iwidth = (x + src_width > dst_width) ? dst_width - x : src_width;		// 处理超出右边界
    int iheight = (y + src_height > dst_height) ? dst_height - y : src_height;	// 处理超出下边界
    if (x < 0) { src += -x;				iwidth -= -x;	x = 0; }				// 处理超出左边界
    if (y < 0) { src += src_width * -y;	iheight -= -y;	y = 0; }				// 处理超出上边界

    // 修正贴图起始位置
    dst += dst_width * y + x;
    // 实现透明贴图
    for (int iy = 0; iy < iheight; ++iy)
    {
        for (int i = 0; i < iwidth; ++i)
        {
            int sa = ((src[i] & 0xff000000) >> 24);//获取阿尔法值
            if (sa != 0)//假如是完全透明就不处理
                if (sa == 255)//假如完全不透明则直接拷贝
                    dst[i] = src[i];
                else//真正需要阿尔法混合计算的图像边界才进行混合
                    dst[i] = ((((src[i] & 0xff0000) >> 16) + ((dst[i] & 0xff0000) >> 16) * (255 - sa) / 255) << 16) | ((((src[i] & 0xff00) >> 8) + ((dst[i] & 0xff00) >> 8) * (255 - sa) / 255) << 8) | ((src[i] & 0xff) + (dst[i] & 0xff) * (255 - sa) / 255);
        }
        dst += dst_width;
        src += src_width;
    }
}

//绘制所有的飞机
void showAircraft(int number)
{
    drawAlpha(&temp_img2, 0, 0, &img_bk);
    if (number==1)
        drawAlpha(&temp_img2, plane.x, plane.y, &img_plane);
    else
        drawAlpha(&temp_img2, plane_1.x, plane_1.y, &img_plane_1);
    drawAlpha(&temp_img2, ufoa.x, ufoa.y, &img_ufoa);
    drawAlpha(&temp_img2, ufob.x, ufob.y, &img_ufob);
    drawAlpha(&temp_img2, ufoc.x, ufoc.y, &img_ufoc);
}

//绘制BOSS和飞机
void showBossandPlane(int number)
{
    drawAlpha(&temp_img3, 0, 0, &img_boss_bk);
    if (number == 1)
        drawAlpha(&temp_img3, plane.x, plane.y, &img_plane);
    else
        drawAlpha(&temp_img3, plane_1.x, plane_1.y, &img_plane_1);
    drawAlpha(&temp_img3, boss.x, boss.y, &img_boss);
}

//同时获取多个输入，操作飞机
void getInput()
{
    int reload_time = 100;//飞机发子弹的间隔时间，单位ms
    static int fire_start = 0;//静态变量，储存开火的时间
    int tmp = clock();
    if (GetAsyncKeyState('W') & 0x8000)
    {
        input |= UPINPUT;
    }
    if (GetAsyncKeyState('S') & 0x8000)
    {
        input |= DOWNINPUT;
    }
    if (GetAsyncKeyState('A') & 0x8000)
    {
        input |= LEFTINPUT;
    }
    if (GetAsyncKeyState('D') & 0x8000)
    {
        input |= RIGHTINPUT;
    }
    if (GetAsyncKeyState('K') & 0x8000)
    {
        if (tmp - fire_start >= reload_time)
        {
            input |= FIREINPUT;
            fire_start = tmp;
        }
    }
}

//同时处理多个输入，调整飞机的位置
void dealInput(int number)
{
    if (number == 1)
    {
        if ((input & UPINPUT) && (plane.y >= 0))
        {
            plane.y -= speed;
        }
        if ((input & DOWNINPUT) && (plane.y <= HEIGHT - 120))
        {
            plane.y += speed;
        }
        if ((input & LEFTINPUT) && (plane.x >= 0))
        {
            plane.x -= speed;
        }
        if ((input & RIGHTINPUT) && (plane.x <= WIDTH - 120))
        {
            plane.x += speed;
        }
        if (input & FIREINPUT)
        {
            if (Timer(300, 0))
            {
                playShootMusic();
                listPushBack(&plane_bullet_list, creatPlaneBullet(0, -20,number));//水平方向无速度，垂直向上速度20
                listPushBack(&plane_bullet_list, creatPlaneBullet(-10, -17.32,number));//30°散开 20*cos30约等于17.32
                listPushBack(&plane_bullet_list, creatPlaneBullet(10, -17.32,number));

            }

        }

    }
    else
    {
        if ((input & UPINPUT) && (plane_1.y >= 0))
        {
            plane_1.y -= plane_1.speed;
        }
        if ((input & DOWNINPUT) && (plane_1.y <= HEIGHT - 120))
        {
            plane_1.y += plane_1.speed;
        }
        if ((input & LEFTINPUT) && (plane_1.x >= 0))
        {
            plane_1.x -= plane_1.speed;
        }
        if ((input & RIGHTINPUT) && (plane_1.x <= WIDTH - 120))
        {
            plane_1.x += plane_1.speed;
        }
        if (input & FIREINPUT)
        {
            if (Timer(200, 0))
            {
                playShootMusic();
                listPushBack(&plane_1_bullet_list, creatPlaneBullet(0, -30,number));//水平方向无速度，垂直向上速度30
                

            }
        }
    }
    input = NOINPUT;
}

//根据从开始到现在的时间，设置休眠的时间
void ctrlFps(int start_time)
{
    clock_t running_time = clock() - start_time;
    if ((14 - running_time) >= 0)//防止睡眠函数使用负数
        Sleep(14 - running_time);//动态睡眠
    TCHAR time_text[50];
    int FPS = 1000 / (clock() - start_time);
    _stprintf_s(time_text, _T("FPS:%d"), FPS);
    settextstyle(25, 0, _T("黑体")); //为了演示，显示fps字体大小不宜太大
    outtextxy(0, 0, time_text);
}

//计时器
int Timer(int duration, int id)
{
    static int startTime[10];
    int endTime = clock();
    if (endTime - startTime[id] > duration)
    {
        startTime[id] = endTime;
        return 1;
    }
    return 0;
}

//UFOA缓慢向前移动，到达一定的位置回去,转圈发射子弹
void ufoaMove()
{
    static int cnt = 0;
    static int dir = 1;//前进
    int ufoa_reload_cnt = 80;//发射子弹的计数器，数值越小发射子弹越快
    int ufoa_fire_num = 20;  //UFOA共发射多少路子弹
    if (1 == ufoa.new_born_flg)//新出生的ufoa ，重置x,y的坐标
    {
        ufoa.new_born_flg = 0;
        ufoa.x = rand() % (WIDTH - ufoa.width);
        ufoa.y = -50;
    }
    if (ufoa.y > 200)//纵坐标大于300，改为后退
    {
        dir = 0; //后退

    }
    else if (ufoa.y < -150)
    {
        dir = 1;
        ufoa.new_born_flg = 1;
    }

    if (dir == 1) //前进
        ufoa.y += ufoa.speed;
    else  //后退
        ufoa.y -= ufoa.speed;

    //cnt到达指定的间隔以后，转圈发射子弹
    if (++cnt % ufoa_reload_cnt == 0)
    {
        for (int i = 0; i < ufoa_fire_num; i++)
        {
            float angle = i * 2 * PI / ufoa_fire_num;
            float vx = 4 * sin(angle);
            float vy = 4 * cos(angle);
            listPushBack(&ufoa_bullet_list, creatUFOA_Bullet(vx, vy));
        }
    }
    if (cnt > 999999) cnt = 0;
}

//UFOB左右快速移动，慢速向下移动
void ufobMove()
{
    static int step = ufob.speed;//spep表示方向与速度
    static int cnt = 0;
    int ufob_reload_cnt = 60;//UFOb  发射子弹的计数器，数值越小发射子弹越快
    if (1 == ufob.new_born_flg)//新出生的ufob ，重置x,y的坐标
    {
        ufob.new_born_flg = 0;
        ufob.x = rand() % (WIDTH - ufob.width);
        ufob.y = -ufob.height;
    }
    //水平撞墙返回
    if ((ufob.x <= 0) || (ufob.x + ufob.width >= WIDTH))
        step = -step;
    ufob.x += step;
    ufob.y++;
    //超出下边界，重生，y坐标重置，x坐标随机
    if (ufob.y >= HEIGHT)
        ufob.new_born_flg = 1;
    if (++cnt % ufob_reload_cnt == 0)
    {
        listPushBack(&ufob_bullet_list, creatUFOB_Bullet(0, 5));
    }
    if (cnt > 999999) cnt = 0;//当计数器超过999999 进行清零
}

//ufoc撞向飞机
void ufocMove()
{
    static float dist_x = 0, dist_y = 0;//ufoc出生时，记录与飞机的横竖距离
    static float tmp_x = 0, tmp_y = 0; //储存x,y坐标的临时变量，浮点型方便计算
    static float vx = 0, vy = 0;
    float step = 1000 / ufoc.speed;      //调整UFO速度
    if (1 == ufoc.new_born_flg)
    {
        ufoc.new_born_flg = 0;
        tmp_x = rand() % (WIDTH - ufoc.width);
        tmp_y = -ufoc.height;
        dist_x = plane.x - tmp_x;
        dist_y = plane.y - tmp_y;
        vx = dist_x / step;
        vy = dist_y / step;
    }
    tmp_x += vx;
    tmp_y += vy;
    ufoc.x = (int)(tmp_x + 0.5);
    ufoc.y = (int)(tmp_y + 0.5);
    //边界判断，可以超出画面，但不超出太多
    if (ufoc.x < -ufoc.width)
        ufoc.new_born_flg = 1;
    else if (ufoc.x > WIDTH + ufoc.width)
        ufoc.new_born_flg = 1;
    //超出下边界，重生，y坐标重置，x坐标随机
    if (ufoc.y >= HEIGHT)
        ufoc.new_born_flg = 1;
}
//boss移动
void bossMove()
{
    static int diry = 1;
    static int dirx = 1;
    static int cnt = 1;
    static int boss_fire_speed = 50;
    static int boss_fire_number = 20;
    end = clock();
    if (diry == 1)
    {
        boss.y += boss.speed;
        if (boss.y > 100)
        {
            diry = 0;
        }
    }
    else if (diry == 0)
    {
        boss.y -= boss.speed;
        if (boss.y < 0)
        {
            diry = 1;
        }
    }
    if (dirx == 1)
    {
        boss.x += boss.speed;
        if (boss.x > 92)
        {
            dirx = 0;
        }
    }
    else if (dirx == 0)
    {
        boss.x -= boss.speed;
        if (boss.x < 0)
        {
            dirx = 1;
        }
    }
    static int i = 0;
    if (end - begin < 7000)
        boss_bullet1();
    else if (end - begin < 14000)
        boss_bullet2();
    else if (end - begin < 21000)
        boss_bullet3();
    else if (end - begin < 40000) {
        i = rand() % 3;
        if (i == 0)
            boss_bullet1();
        if (i == 1)
            boss_bullet2();
        if (i == 2)
            boss_bullet3();
    }
    else if (end - begin < 55000)
        boss_bullet4();
    else if (end - begin > 55000)
        plane.life = -1;

   
}

//在某链表尾部插入一个数据
void listPushBack(list** pplist, list* newNode)
{
    if (*pplist == NULL)//如果链表为空，那么新增的节点就是第一个
    {
        *pplist = newNode;
        return;
    }
    list* cur = *pplist;
    while (cur->pnext != NULL)//找到最后一个节点
    {
        cur = cur->pnext;
    }
    cur->pnext = newNode;//插入新的节点
}

//飞机发射的子弹，增加一个节点
list* creatPlaneBullet(float vx, float vy,int number)
{
    list* p = (list*)malloc(sizeof(list));
    if (number == 1)
    {
        p->x = plane.x + plane.width / 2 - 25;
        p->y = plane.y;
        p->damage = 75;
    }
    else
    {
        int n = rand()%25;
        p->x = plane_1.x + plane_1.width / 2 +5- n;
        p->y = plane_1.y;
        p->damage = 95;
    }
    p->vx = vx;
    p->vy = vy;//速度
    p->isExist = 1;
    p->pnext = NULL;
    return p;
}

//ufoa发射的子弹，增加一个节点
list* creatUFOA_Bullet(float vx, float vy)
{
    list* p = (list*)malloc(sizeof(list));
    p->x = ufoa.x + ufoa.width / 2+10;//中间
    p->y = ufoa.y + ufoa.height;   //下方
    p->vx = vx;
    p->vy = vy;//速度
    p->damage = 10;
    p->isExist = 1;
    p->pnext = NULL;
    return p;
}

//ufoB发射的子弹，增加一个节点
list* creatUFOB_Bullet(float vx, float vy)
{
    list* p = (list*)malloc(sizeof(list));
    p->x = ufob.x + ufob.width / 2;//中间
    p->y = ufob.y + ufob.height;   //下方
    p->vx = vx;
    p->vy = vy;//速度
    p->damage = 20;
    p->isExist = 1;
    p->pnext = NULL;
    return p;
}

//修改某链中所有节点的坐标。
void listChangeXY(list** pplist)
{
    if (*pplist == NULL)//如果链表为空，那么新增的节点就是第一个
        return;
    list* cur = *pplist;//curret指向第一个节点
    while (cur != NULL)//遍历链表
    {
        cur->x += cur->vx;
        cur->y += cur->vy;
        //判断子弹是否离开视野
        if ((cur->y < -20) || (cur->y > HEIGHT) || (cur->x > WIDTH) || (cur->y < -20))
            cur->isExist = 0;
        cur = cur->pnext;//指向下一个节点
    }
}

//删除链表中isExist为0的节点
void listRemoveNode(list** pplist)
{
    if (*pplist == NULL)//如果链表为空，就没有可删除的节点了
        return;
    list* cur = *pplist;//curret先指向第一个节点
    list* prev = NULL;  //previous指向上一个节点的指针
    while (cur != NULL)//遍历链表
    {
        if (cur->isExist == 0)//判断节点是否需要删除
        {
            if (*pplist == cur)//如果删除的是第一个节点
            {
                *pplist = cur->pnext;  //更改链表的地址，让下一个节点作为头结点 ，如果没有节点，则链表为空
                free(cur);             //释放当前节点（第一个节点的）空间
                cur = *pplist;         //让cur指向下一个节点
            }
            else
            {
                prev->pnext = cur->pnext;  //记录下一个节点的地址
                free(cur);                 //释放当前节点空间
                cur = prev;                //当前节点变成前一个节点
            }
        }
        else //如果不需要删除节点，储存当前节点为前一个节点，然后指向下一个节点
        {
            prev = cur;
            cur = cur->pnext;
        }
    }
}

//绘制发出来的子弹
void showBullet(int number)
{
    //判断飞机子弹是否击中，更改敌机生命和子弹状态
    bulletHitUFO(&ufoa,number);
    bulletHitUFO(&ufob,number);
    bulletHitUFO(&ufoc,number);

    //判断敌机子弹是否击中，更改飞机生命和子弹状态
    bulletHitPlane(ufoa_bullet_list,number);
    bulletHitPlane(ufob_bullet_list,number);

    //飞机发射的子弹
    if (number == 1)
    {
        listChangeXY(&plane_bullet_list);//计算子弹新的位置
        listRemoveNode(&plane_bullet_list);//超出视野或者击中飞行器的子弹删除掉
        for (list* cur = plane_bullet_list; cur != NULL; cur = cur->pnext)
        {
            drawAlpha(&temp_img2, cur->x, cur->y, &img_plane_bullet);
        }
    }
    else
    {
        listChangeXY(&plane_1_bullet_list);//计算子弹新的位置
        listRemoveNode(&plane_1_bullet_list);//超出视野或者击中飞行器的子弹删除掉
        for (list* cur = plane_1_bullet_list; cur != NULL; cur = cur->pnext)
        {
            drawAlpha(&temp_img2, cur->x, cur->y, &img_plane_1_bullet);
        }
    }

    //ufoa发出的子弹
    listChangeXY(&ufoa_bullet_list);//计算子弹新的位置
    listRemoveNode(&ufoa_bullet_list);//超出视野或者击中飞行器的子弹删除掉
    for (list* cur = ufoa_bullet_list; cur != NULL; cur = cur->pnext)
    {
        drawAlpha(&temp_img2, cur->x - 10, cur->y - 10, &img_ufoa_bullet);
    }

    //ufob发出的子弹
    listChangeXY(&ufob_bullet_list);//计算子弹新的位置
    listRemoveNode(&ufob_bullet_list);//超出视野或者击中飞行器的子弹删除掉
    for (list* cur = ufob_bullet_list; cur != NULL; cur = cur->pnext)
    {
        drawAlpha(&temp_img2, cur->x - 15, cur->y - 30, &img_ufob_bullet);
    }

}

void showBullet_boss(int number)
{
    //判断子弹是否击中boss
    bulletHitUFO(&boss, number);
    //判断子弹是否击中plane
    bulletHitPlane(boss_bullet_list_1,number);
    bulletHitPlane(boss_bullet_list_2, number);
    bulletHitPlane(boss_bullet_list_3, number);
    bulletHitPlane(boss_bullet_list_4, number);
    //飞机发射的子弹
    if (number == 1)
    {
        listChangeXY(&plane_bullet_list);//计算子弹新的位置
        listRemoveNode(&plane_bullet_list);//超出视野或者击中飞行器的子弹删除掉
        for (list* cur = plane_bullet_list; cur != NULL; cur = cur->pnext)
        {
            drawAlpha(&temp_img3, cur->x, cur->y, &img_plane_bullet);
        }
    }
    else
    {
        listChangeXY(&plane_1_bullet_list);//计算子弹新的位置
        listRemoveNode(&plane_1_bullet_list);//超出视野或者击中飞行器的子弹删除掉
        for (list* cur = plane_1_bullet_list; cur != NULL; cur = cur->pnext)
        {
            drawAlpha(&temp_img3, cur->x, cur->y, &img_plane_1_bullet);
        }
    }
    //判断boss的子弹是否击中飞机
    //boss子弹1
    listChangeXY(&boss_bullet_list_1);//计算子弹新的位置
    listRemoveNode(&boss_bullet_list_1);//超出视野或者击中飞行器的子弹删除掉
    for (list* cur = boss_bullet_list_1; cur != NULL; cur = cur->pnext)
    {
        drawAlpha(&temp_img3, cur->x - 10, cur->y - 10, &img_boss_bullet_1);
    }
    //boss子弹2
    listChangeXY(&boss_bullet_list_2);//计算子弹新的位置
    listRemoveNode(&boss_bullet_list_2);//超出视野或者击中飞行器的子弹删除掉
    for (list* cur = boss_bullet_list_2; cur != NULL; cur = cur->pnext)
    {
        drawAlpha(&temp_img3, cur->x - 10, cur->y - 10, &img_boss_bullet_2);
    }
    //boss子弹3
    listChangeXY(&boss_bullet_list_3);//计算子弹新的位置
    listRemoveNode(&boss_bullet_list_3);//超出视野或者击中飞行器的子弹删除掉
    for (list* cur = boss_bullet_list_3; cur != NULL; cur = cur->pnext)
    {
        drawAlpha(&temp_img3, cur->x - 10, cur->y - 10, &img_boss_bullet_3);
    }
    //boss子弹4
    listChangeXY(&boss_bullet_list_4);//计算子弹新的位置
    listRemoveNode(&boss_bullet_list_4);//超出视野或者击中飞行器的子弹删除掉
    for (list* cur = boss_bullet_list_4; cur != NULL; cur = cur->pnext)
    {
        drawAlpha(&temp_img3, cur->x - 10, cur->y - 10, &img_boss_bullet_4);
    }
   
}

//判断飞机的子弹是否击中UFO，执行相应的加分与减命的操作
void bulletHitUFO(aircraft* tmp,int number)
{
    if (number == 1)
    {
        for (list* cur = plane_bullet_list; cur != NULL; cur = cur->pnext)
        {
            //子弹在UFO的矩形图片内时，认为击中
            if ((cur->x +10> tmp->x) && (cur->x +10< tmp->x + tmp->width))
            {
                if ((cur->y > tmp->y) && (cur->y < tmp->y + tmp->height))
                {
                    tmp->life -= cur->damage;//飞行器生命值 - 子弹的伤害
                    cur->isExist = 0;  //清除子弹的存在标记
                }
            }
        }
    }
    else
    {
        for (list* cur = plane_1_bullet_list; cur != NULL; cur = cur->pnext)
        {
            //子弹在UFO的矩形图片内时，认为击中
            if ((cur->x +10> tmp->x) && (cur->x +10< tmp->x + tmp->width))
            {
                if ((cur->y > tmp->y) && (cur->y < tmp->y + tmp->height))
                {
                    tmp->life -= cur->damage;//飞行器生命值 - 子弹的伤害
                    cur->isExist = 0;  //清除子弹的存在标记
                }
            }
        }
    }

        
}

//飞行器重生  参数为飞行器的地址，以及重生的血量
void aircraftReborn(aircraft* tmp, int life)
{
    tmp->new_born_flg = 1;
    tmp->life = life;
}

//飞行器生存判断
void aircraftLifeJudge()
{
    if (ufoa.life <= 0)
    {
        //aircraftReborn(&ufoa, ufoa.life);//这是错误写法
        aircraftReborn(&ufoa, UFOA_LIFE);
        score += UFOA_LIFE;
    }
    if (ufob.life <= 0)
    {
        aircraftReborn(&ufob, UFOB_LIFE);
        score += UFOB_LIFE;
    }
    if (ufoc.life <= 0)
    {
        aircraftReborn(&ufoc, UFOC_LIFE);
        score += UFOC_LIFE;
    }
    if (plane.life <= 0)
    {
        game_over = 1;
   }
}

//UFO是否与飞机碰撞  判断UFO下方中间的点,中间偏左与中间偏右的点，是否处于飞行器的范围内
void ufoCrash(aircraft* tmp)
{
    triangle tri = getPlaneTriangle(number);//获取飞机的三角形参数
    if (isPointInTriangle(tri, tmp->x + tmp->width / 2, tmp->y + tmp->height)
        || isPointInTriangle(tri, tmp->x + tmp->width / 4, tmp->y + tmp->height / 2)
        || isPointInTriangle(tri, tmp->x + tmp->width - tmp->width / 4, tmp->y + tmp->height / 2))
    {
        plane.life -= PLANE_LIFE / 2;//飞船掉一半的最大生命值
        tmp->life = 0;//产生撞击的UFO死掉
    }
}

//飞机的撞击判断
void ufosCrashJudge()
{
    ufoCrash(&ufoa);
    ufoCrash(&ufob);
    ufoCrash(&ufoc);
}

//2个向量的叉乘，结果仍然是向量，正负可以表示方向
float crossProduct(vector a, vector b)
{
    float tmp = a.x * b.y - a.y * b.x;
    return tmp;
}

//判断点(x,y)是否在三角形内
int isPointInTriangle(triangle tri, float x, float y)
{
    vector pa = getVector(tri.ax, tri.ay, x, y);//向量pa，是a-p
    vector pb = getVector(tri.bx, tri.by, x, y);//向量pb，是b-p
    vector pc = getVector(tri.cx, tri.cy, x, y);//向量pc，是c-p
    float t1 = crossProduct(pa, pb);
    float t2 = crossProduct(pb, pc);
    float t3 = crossProduct(pc, pa);
    return t1 * t2 >= 0 && t1 * t3 >= 0 && t2 * t3 >= 0;
}

//传入2组坐标，生成向量
vector getVector(float x1, float y1, float x2, float y2)
{
    vector tmp;
    tmp.x = x2 - x1;
    tmp.y = y2 - y1;
    return tmp;
}

//根据飞机图片的x 与 y坐标 来构建一个三角形，用于碰撞判断
triangle getPlaneTriangle(int number)
{
    triangle tmp;
    //a 是最上边的点，b 是右下， c是左下。
    if (number == 1)
    {
        tmp.ax = plane.x + plane.width / 2;
        tmp.ay = plane.y;
        tmp.bx = plane.x + plane.width;
        tmp.by = plane.y + plane.height;
        tmp.cx = plane.x;
        tmp.cy = plane.y + plane.height;
    }
    else
    {
        tmp.ax = plane_1.x + plane_1.width / 2;
        tmp.ay = plane_1.y;
        tmp.bx = plane_1.x + plane_1.width;
        tmp.by = plane_1.y + plane_1.height;
        tmp.cx = plane_1.x;
        tmp.cy = plane_1.y + plane_1.height;
    }
    return tmp;
}

//判断UFO的子弹是否击中飞机，执行相应的加分与减命的操作,参数是UFO的子弹链表
void bulletHitPlane(list* bullet_list,int number)
{
    if (number == 1)
    {
        for (list* cur = bullet_list; cur != NULL; cur = cur->pnext)
        {
            //子弹在飞机的矩形图片内时，再判断是否在飞机的三角形内，减少计算量
            if (((cur->x > plane.x) && (cur->x < plane.x + plane.width))||((cur->x+cur->width>plane.x)&&(cur->x+cur->width<plane.x+plane.width)))
            {
                if (((cur->y > plane.y) && (cur->y < plane.y + plane.height))|| ((cur->y+cur->height > plane.y) && (cur->y +cur->height< plane.y + plane.height)))
                {
                    triangle tri = getPlaneTriangle(number);//获取飞机的三角形参数
                    if (isPointInTriangle(tri, cur->x, cur->y)|| isPointInTriangle(tri, cur->x+cur->width, cur->y+cur->height)|| isPointInTriangle(tri, cur->x, cur->y + cur->height)|| isPointInTriangle(tri, cur->x + cur->width, cur->y ))//子弹与飞机相撞
                    {
                        plane.life -= cur->damage;
                        cur->isExist = 0;
                    }
                }
            }
        }
    }
    else
    {
        for (list* cur = bullet_list; cur != NULL; cur = cur->pnext)
        {
            //子弹在飞机的矩形图片内时，再判断是否在飞机的三角形内，减少计算量
            if (((cur->x > plane_1.x) && (cur->x < plane_1.x + plane_1.width)) || ((cur->x + cur->width > plane_1.x) && (cur->x + cur->width < plane_1.x + plane_1.width)))
            {
                if (((cur->y > plane_1.y) && (cur->y < plane_1.y + plane_1.height)) || ((cur->y + cur->height > plane_1.y) && (cur->y + cur->height < plane_1.y + plane_1.height)))
                {
                    triangle tri = getPlaneTriangle(number);//获取飞机的三角形参数
                    if (isPointInTriangle(tri, cur->x, cur->y) || isPointInTriangle(tri, cur->x + cur->width, cur->y + cur->height) || isPointInTriangle(tri, cur->x, cur->y + cur->height) || isPointInTriangle(tri, cur->x + cur->width, cur->y))//子弹与飞机相撞
                    {
                        plane_1.life -= cur->damage;
                        cur->isExist = 0;
                    }
                }
            }
        }
    }
 }

//在指定的位置显示分数
void showScore(int x, int y, int score)
{
    TCHAR time_text[50];
    _stprintf_s(time_text, _T("Score:%d"), score);
    settextstyle(25, 0, _T("黑体"));
    outtextxy(x, y, time_text);
}

//显示开场界面
void showBeginPicture()
{

    drawAlpha(&temp_img1, 0, 0, &img_bk);
    drawAlpha(&temp_img1, (WIDTH - 400) / 2, 150, &img_title);
    drawAlpha(&temp_img1, (WIDTH - 162) / 2, 300, &img_start);//绘制开始按钮
    drawAlpha(&temp_img1, (WIDTH - 168) / 2, 400, &img_button);
    drawAlpha(&temp_img1, (WIDTH - 168) / 2, 500, &img_button);
    putimage(0, 0, &temp_img1);
    setbkmode(TRANSPARENT);// 字体透明
    settextcolor(BGR(0xFFEC8B));
    settextstyle(25, 0, _T("黑体"));
    outtextxy((WIDTH - 168) / 2 + 29, 410, _T("游戏说明"));
    outtextxy((WIDTH - 168) / 2 + 29, 510, _T("制作团队"));
    dealButton();
    FlushBatchDraw();
}

//按钮
//判断点击是否在区域内
bool inArea(int mx, int my, int x, int y, int w, int h)
{
    if (mx > x && mx<x + w && my>y && my < y + h)
    {
        return true;
    }
    return false;
}

bool button(int x, int y, int w, int h)
{
    //判断按钮是否被点击
    if (msg.message == WM_LBUTTONDOWN && inArea(msg.x, msg.y, x, y, w, h))
    {
        return true;
    }
    return false;
}

//获取消息
bool getMessageButton(int x, int y, int w, int h)
{
    peekmessage(&msg, EX_MOUSE);
    if (button(x, y, w, h))
    {
        return true;
    }
    return false;
}

//音乐音效函数
//开场背景音乐
void playBgmMusic()
{
    mciSendString(_T("open res\\bgm.mp3 alias bgm"), NULL, 0, NULL);
    mciSendString(_T("play bgm repeat"), NULL, 0, NULL);//循环播放
}

//战斗背景音乐
void playFightMusic()
{
    mciSendString(_T("open res\\fight_bk.mp3 alias f_bgm"), NULL, 0, NULL);
    mciSendString(_T("play f_bgm repeat"), NULL, 0, NULL);//循环播放
}

//关闭开场背景音乐
void closeBgmMusic()
{
    mciSendString(_T("close bgm"), NULL, 0, NULL);
}

//关闭战斗背景音乐
void closeFightMusic()
{
    mciSendString(_T("close f_bgm"), NULL, 0, NULL);
}

//播放爆炸音效
void playBoomMusic()
{
    mciSendString(_T("close boom"), NULL, 0, NULL);
    mciSendString(_T("open res\\boom.mp3 alias boom"), NULL, 0, NULL);
    mciSendString(_T("play boom "), NULL, 0, NULL);//单次播放
}

//播放爆炸音效
void playBoom2Music()
{
    mciSendString(_T("close boom2"), NULL, 0, NULL);
    mciSendString(_T("open res\\boom2.mp3 alias boom2"), NULL, 0, NULL);
    mciSendString(_T("play boom2 "), NULL, 0, NULL);//单次播放
}

void playBoom3Music()
{
    mciSendString(_T("close boom3"), NULL, 0, NULL);
    mciSendString(_T("open res\\boom3.mp3 alias boom3"), NULL, 0, NULL);
    mciSendString(_T("play boom3 "), NULL, 0, NULL);//单次播放
}

//播放射击音效
void playShootMusic()
{
    mciSendString(_T("close shoot"), NULL, 0, NULL);
    mciSendString(_T("open res\\shoot.mp3 alias shoot"), NULL, 0, NULL);
    mciSendString(_T("play shoot"), NULL, 0, NULL);//单次播放
}
//播放Boss提示音
void playWarnMusic()
{
    mciSendString(_T("open res\\warn.mp3 alias warn"), NULL, 0, NULL);
    mciSendString(_T("play warn"), NULL, 0, NULL);//循环2次
}

//播放boss战斗背景音乐
void playBossMusic()
{
    mciSendString(_T("open res\\boss.mp3 alias boss"), NULL, 0, NULL);
    mciSendString(_T("play boss repeat"), NULL, 0, NULL);//循环
}

//清理子弹函数实现
void clearBullet(list** pplist)
{
    if (*pplist == NULL)
        return;
    list* cur = *pplist;//curret指向第一个节点
    while (cur != NULL)//遍历链表
    {
        cur->isExist = 0;//所有的子弹全部清除
        cur = cur->pnext;//指向下一个节点
    }
    listRemoveNode(pplist);
}

//清理所有在场的子弹
void clearAllBullet()
{
    clearBullet(&plane_bullet_list);
    clearBullet(&ufoa_bullet_list);
    clearBullet(&ufob_bullet_list);
}

//结束界面
void showGameOver()
{
    settextcolor(BGR(0xFFEC8B));
    settextstyle(80, 0, _T("微软雅黑"));
    outtextxy(WIDTH / 2 - 160, 280, _T("GAME OVER"));
    outtextxy(WIDTH / 2 - 160, 360, _T("按空格键继续"));
    FlushBatchDraw();
    while (' ' != _getch());//等待用户输入空格
    score = 0;//重置分数
    game_over = 0;//重置标记
    dataInit();//重置飞行器的属性
    clearAllBullet();//清除在场的子弹
    showBeginPicture();//返回开场界面重新开始
}

//处理按钮
void dealButton()
{
    while (1)//获取开始游戏按钮消息
    {
        if (getMessageButton((WIDTH - 162) / 2, 300, 161, 43))//开始游戏
        {
            menu = Start;
            return;
        }
        else if (getMessageButton((WIDTH - 168) / 2, 400, 168, 43))//游戏说明
        {
            menu = Destination;
            drawAlpha(&temp_img1, 0, 0, &img_bk);
            drawAlpha(&temp_img1, 10, 20, &img_back);
            drawAlpha(&temp_img1, (WIDTH - 460) / 2, 150, &img_textbox);
            putimage(0, 0, &temp_img1);
            showIntro();
            while (1) {
                if (getMessageButton(10, 20, 61, 37))
                {
                    showBeginPicture();
                    break;
                }

            }
        }
        else if (getMessageButton((WIDTH - 168) / 2, 500, 168, 43))//制作团队
        {
            menu = Team;
            drawAlpha(&temp_img1, 0, 0, &img_bk);
            drawAlpha(&temp_img1, 10, 20, &img_back);
            drawAlpha(&temp_img1, (WIDTH - 460) / 2, 150, &img_textbox);
            putimage(0, 0, &temp_img1);
            setbkmode(TRANSPARENT);// 字体透明
            settextcolor(BGR(0xFFEC8B));
            settextstyle(30, 0, _T("黑体"));
            outtextxy((WIDTH - 168) / 2 + 10, 260, _T("******"));
            outtextxy((WIDTH - 168) / 2 + 5, 400, _T("**：***"));
            outtextxy((WIDTH - 168) / 2 + 5, 460, _T("**：***"));
            outtextxy((WIDTH - 168) / 2 + 5, 520, _T("**：***"));
            outtextxy((WIDTH - 168) / 2 + 5, 580, _T("**：***"));
            while (1) {
                if (getMessageButton(10, 20, 61, 37))
                {
                    showBeginPicture();
                    break;
                }
            }



        }
    }
}

//选择机型
int choosePlane()
{
    drawAlpha(&temp_img1, 0, 0, &img_bk);
    drawAlpha(&temp_img1, (WIDTH - 460) / 2, 150, &img_textbox);
    drawAlpha(&temp_img1, (WIDTH-plane.width)/2,400, & img_plane);
    drawAlpha(&temp_img1, (WIDTH - plane_1.width) / 2, 600, &img_plane_1);
    putimage(0, 0, &temp_img1);
    setbkmode(TRANSPARENT);// 字体透明
    settextcolor(BGR(0xFFEC8B));
    settextstyle(30, 0, _T("黑体"));
    outtextxy((WIDTH - 168) / 2-10 , 260, _T("请选择您的飞机"));
    while (1)
    {
        if (getMessageButton((WIDTH - plane.width) / 2, 400, plane.width, plane.height))
        {
            return 1;
        }
        else if (getMessageButton((WIDTH - plane_1.width) / 2, 600, plane_1.width, plane_1.height))
        {
            return 2;
        }
    }
    

    
    FlushBatchDraw();
}

//生成战斗界面
void showFightPicture()
{
    drawAlpha(&temp_img2, 0, 0, &img_fight_bk);
    putimage(0, 0, &img_fight_bk);
    FlushBatchDraw();
}

//在指定的位置显示生命值
void showLife(int x, int y, int number)
{
    if (number == 1)
    {
        TCHAR time_text[50];
        _stprintf_s(time_text, _T("Life:%d"), plane.life);
        outtextxy(x, y, time_text);
    }
    else
    {
        TCHAR time_text[50];
        _stprintf_s(time_text, _T("Life:%d"), plane_1.life);
        outtextxy(x, y, time_text);
    }
}

//展示BOSS背景
void showBossbk()
{
    drawAlpha(&temp_img3, 0, 0, &img_boss_bk);
    
    drawAlpha(&temp_img3, (WIDTH - 225) / 2, 100, &img_warn);
    putimage(0, 0, &img_boss_bk);
    FlushBatchDraw();
}

//定时显示警告
void showWarn()
{
    clock_t warnbegin;
    clock_t warnend;
    warnbegin = clock();
    warnend = clock();
    while (warnend - warnbegin < 3000)
    {
        drawAlpha(&temp_img3, 0, 0, &img_boss_bk);
        drawAlpha(&temp_img3, (WIDTH - 225) / 2, 100, &img_warn);
        putimage(0, 0, &temp_img3);
        FlushBatchDraw();
        warnend = clock();
    }
}

void showBossLife()
{
    
    drawAlpha(&temp_img3, 0, 30, &img_boss_title);
    drawAlpha(&temp_img3, 70, 30, &img_boss_life);
    setlinecolor(RGB(255,253,85));
    setlinestyle(PS_SOLID, 20);
    linelife = (boss.life/15000.0) * 520 + 100;
    line(100, 50, linelife,50);
    FlushBatchDraw();

}

//boss子弹1
list* creatBoss_Bullet_1(float vx, float vy)
{
    list* p = (list*)malloc(sizeof(list));
    p->x = boss.x + boss.width / 2 + 10;//中间
    p->y = boss.y + boss.height;   //下方
    p->vx = vx;
    p->vy = vy;//速度
    p->width = 20;
    p->height = 20;
    p->damage = 10;
    p->isExist = 1;
    p->pnext = NULL;
    return p;
}

//boss子弹2
list* creatBoss_Bullet_2(float vx, float vy)
{
    static int i = 1;
    static int n = 1;
    list* p = (list*)malloc(sizeof(list));
    p->x = boss.x + boss.width / 2 + 10+n*100;//中间
    p->y = boss.y + boss.height;   //下方
    p->vx = vx;
    p->vy = vy;//速度
    p->width = 60;
    p->height = 60;
    p->damage = 20;
    p->isExist = 1;
    p->pnext = NULL;
    i++;
    n = i % 4-2;
    return p;
}

//boss子弹3
list* creatBoss_Bullet_3(float vx, float vy)
{
    list* p = (list*)malloc(sizeof(list));
    if (vx > 0)
    {
        p->x = boss.x + 100;//左侧
    }
    else if (vx < 0)
    {
        p->x = boss.x+boss.width -100;//右侧
    }
    else
        p->x = boss.x + boss.width/2+10;//中间
    p->y = boss.y + boss.height;   //下方
    p->vx = vx;
    p->vy = vy;//速度
    p->width = 20;
    p->height = 128;
    p->damage = 30;
    p->isExist = 1;
    p->pnext = NULL;
    return p;
}

//boss子弹4
list* creatBoss_Bullet_4(float vx, float vy)
{
    static int i = 0;
    list* p = (list*)malloc(sizeof(list));
    p->x = i*80;//中间
    p->y = 400;   //下方
    p->vx = vx;
    p->vy = vy;//速度
    p->width = 10;
    p->height = 700;
    p->damage = 200;
    p->isExist = 1;
    p->pnext = NULL;
    i++;
    return p;    
}

//boss子弹1
void boss_bullet1()
{
    //cnt到达指定的间隔以后，转圈发射子弹1
    static int cnt = 1;
    static int boss_fire_speed = 50;
    static int boss_fire_number = 20;
    if (++cnt % boss_fire_speed == 0)
    {
        for (int i = 0; i < boss_fire_number; i++)
        {
            float angle = i * 2 * PI / boss_fire_number;
            float vx = 4 * sin(angle);
            float vy = 4 * cos(angle);
            listPushBack(&boss_bullet_list_1, creatBoss_Bullet_1(vx, vy));
        }
    }
    if (cnt > 999999) cnt = 0;
}

//boss子弹2
void boss_bullet2()
{
    //cnt到达指定的间隔以后，转圈发射子弹2
    static int cnt = 1;
    static int boss_fire_speed = 100;
    if (++cnt % boss_fire_speed == 0)
    {
        float vx1, vy1, vx2, vy2, vx3, vy3;
        vx1 = 2 * sin(PI / 6);
        vy1 = 2 * cos(PI / 6);
        vx2 = 0;
        vy2 = 2;
        vx3 = -2 * sin(PI / 6);
        vy3 = 2 * cos(PI / 6);
        
        listPushBack(&boss_bullet_list_2, creatBoss_Bullet_2(vx1, vy1));
        listPushBack(&boss_bullet_list_2, creatBoss_Bullet_2(vx2, vy2));
        listPushBack(&boss_bullet_list_2, creatBoss_Bullet_2(vx3, vy3));
    }
}

//boss子弹3
void boss_bullet3()
{
    static int cnt = 1;
    static int boss_fire_speed = 80;
    if (++cnt % boss_fire_speed == 0)
    {
        float vx1, vy1, vx2, vy2, vx3, vy3;
        vx1 = 4 * sin(PI / 3);
        vy1 = 4 * cos(PI / 3);
        vx2 = 0;
        vy2 = 4;
        vx3 = -4 * sin(PI / 3);
        vy3 = 4 * cos(PI / 3);

        listPushBack(&boss_bullet_list_3, creatBoss_Bullet_3(vx1, vy1));
        listPushBack(&boss_bullet_list_3, creatBoss_Bullet_3(vx2, vy2));
        listPushBack(&boss_bullet_list_3, creatBoss_Bullet_3(vx3, vy3));
    }
}

//boss子弹4
void boss_bullet4()
{
    static int cnt = 1;
    static int boss_fire_speed = 70;
    if (++cnt % boss_fire_speed == 0)
    {
        float vx = 0;
        float vy = 0;
        listPushBack(&boss_bullet_list_4, creatBoss_Bullet_4(vx, vy));
        
    }
    if (cnt > 999999) cnt = 0;
}

//展示胜利界面
void showWin()
{
    settextcolor(BGR(0xFFEC8B));
    settextstyle(80, 0, _T("微软雅黑"));
    outtextxy(WIDTH / 2 - 200, 280, _T("恭喜你挑战成功"));
    outtextxy(WIDTH / 2 - 250, 400, _T("你的分数是"));
    TCHAR time_text[50];
    _stprintf_s(time_text, _T("%d"), score);
    settextstyle(80, 0, _T("黑体"));
    outtextxy(WIDTH / 2+100, 400, time_text);
    FlushBatchDraw();
    score = 0;//重置分数
    game_over = 0;//重置标记
    dataInit();//重置飞行器的属性
    clearAllBullet();//清除在场的子弹
    showBeginPicture();//返回开场界面重新开始
    _getch();
    
}

//开头说明
void showIntro()
{
    settextcolor(BGR(0xFFEC8B));
    settextstyle(30, 0, _T("微软雅黑"));
    outtextxy(120, 250, _T("1.打开声音食用效果更佳"));
    outtextxy(120,300, _T("2.请切换到英文输入法"));
    outtextxy(120, 350, _T("3.游戏分为两个阶段：第一阶段为小兵阶段"));
    outtextxy(120, 400, _T("坚持20s可开启第二阶段，第二阶段为boss"));
    outtextxy(120, 450, _T("阶段，boss阶段分为三个阶段，第三阶段"));
    outtextxy(120, 500, _T("boss极其强大，所以请在前两个阶段击败"));
    outtextxy(120, 550, _T("4.飞机有两种，1号子弹散布血量低移速高"));
    outtextxy(120, 600, _T("2号子弹集中多血量高移速低"));
    outtextxy(120, 650, _T("WASD移动，K开火"));
}