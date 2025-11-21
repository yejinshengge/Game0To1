#include <iostream>


const char _map[] = R"(########
#..P   #
#oo    #
#      #
########)";

const int MAP_WIDTH = 8;// 地图长度
const int MAP_HEIGHT = 5;// 地图宽度

// 地图物体枚举
enum MapObject
{
    NONE = 0,
    WALL = 1, // 墙
    PLAYER = 2,// 玩家
    TARGET = 3,// 目标点
    BOX = 4,// 箱子
    PLAYER_ON_TARGET = 5,// 玩家在目标点上
    BOX_ON_TARGET = 6,// 箱子在目标点上

    UNKNOWN = -1,// 无法识别
};

// 初始化
void Init(MapObject* objects,int width,int height,const char* mapData);
// 渲染
void Draw(const MapObject* objects,int width,int height);
// 更新
void Update(MapObject* objects,char input,int width,int height);
// 检查输赢
bool CheckClear(const MapObject* objects,int width,int height);

int main(int argc, char* argv[])
{
    // 创建场景游戏物体数组
    MapObject* objects = new MapObject[static_cast<size_t>(MAP_WIDTH) * MAP_HEIGHT];

    // 初始化
    Init(objects,MAP_WIDTH,MAP_HEIGHT,_map);

    // 主循环
    while (true) {
        // 绘制
        Draw(objects,MAP_WIDTH,MAP_HEIGHT);
        // 检查是否胜利
        if(CheckClear(objects,MAP_WIDTH,MAP_HEIGHT)){
            break;
        }

        std::cout<<"请输入方向: w(上) a(左) s(下) d(右)"<<std::endl;
        // 等待输入
        char input;
        std::cin>>input;
        // 更新
        Update(objects,input,MAP_WIDTH,MAP_HEIGHT);
    }

    // 胜利
    std::cout<<"胜利"<<std::endl;

    // 释放资源
    delete[] objects;
    objects = nullptr;

    return 0;
}

// 初始化
void Init(MapObject* objects,int width,int height,const char* mapData)
{
    const char* index = mapData;
    // 初始化地图数据
    int x = 0,y = 0;
    while (*index != '\0') {
        MapObject obj;
        switch (*index) {
            case ' ': obj = NONE; break;
            case '#': obj = WALL; break;
            case 'p': obj = PLAYER; break;
            case '.': obj = TARGET; break;
            case 'o': obj = BOX; break;
            case 'P': obj = PLAYER_ON_TARGET; break;
            case 'X': obj = BOX_ON_TARGET; break;
            case '\n':
                x = 0;
                y++;
                obj = UNKNOWN;
                break;
            default: obj = UNKNOWN; break;
        }
        if(obj != UNKNOWN){
            objects[y * width + x] = obj;
            x++;
        }
        index++;
    }
}

// 绘制
void Draw(const MapObject* objects,int width,int height)
{
    const char font[] = {' ','#','p','.','o','P','X',};

    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            MapObject obj = objects[y * width + x];
            std::cout<<font[obj];
        }
        std::cout<<std::endl;
    }
}

// 更新
void Update(MapObject* objects,char input,int width,int height)
{
    // 处理输入
    int dx = 0,dy = 0;
    switch (input) {
        case 'w': dy = -1; break;
        case 'a': dx = -1; break;
        case 's': dy = 1; break;
        case 'd': dx = 1; break;
        default: return;
    }
    // 找到玩家位置
    int curPos = -1;
    for (int i = 0; i < width * height; i++) {
        if(objects[i] == PLAYER || objects[i] == PLAYER_ON_TARGET){
            curPos = i;
            break;
        }
    }
    // 当前位置
    int curX = curPos % width;
    int curY = curPos / width;
    // 目标位置
    int tarX = curX + dx;
    int tarY = curY + dy;
    int tarPos = tarY * width + tarX;
    // 判断是否超出边界
    if(tarX < 0 || tarX >= width || tarY < 0 || tarY >= height){
        return;
    }

    // 移动后是空或目标点
    if(objects[tarPos] == NONE || objects[tarPos] == TARGET){
        // 修改移动后位置的物体
        objects[tarPos] = (objects[tarPos] == TARGET) ? PLAYER_ON_TARGET : PLAYER;
        // 修改当前位置的物体
        objects[curPos] = (objects[curPos] == PLAYER_ON_TARGET) ? TARGET : NONE;
    }
    // 移动后的位置是箱子
    else if(objects[tarPos] == BOX || objects[tarPos] == BOX_ON_TARGET){
        // 下一个位置
        int tarX2 = tarX + dx;
        int tarY2 = tarY + dy;

        // 是否超出边界
        if(tarX2 < 0 || tarX2 >= width || tarY2 < 0 || tarY2 >= height){
            return;
        }
        // 下一个位置的物体
        int tarPos2 = tarY2 * width + tarX2;
        if(objects[tarPos2] == NONE || objects[tarPos2] == TARGET){
            // 修改下一个位置的物体
            objects[tarPos2] = (objects[tarPos2] == TARGET) ? BOX_ON_TARGET : BOX;
            // 修改目标位置的物体
            objects[tarPos] = (objects[tarPos] == BOX_ON_TARGET) ? PLAYER_ON_TARGET : PLAYER;
            // 修改当前位置的物体
            objects[curPos] = (objects[curPos] == PLAYER_ON_TARGET) ? TARGET : NONE;
        }
    }
}

// 检查是否胜利
bool CheckClear(const MapObject* objects,int width,int height)
{
    for (int i = 0; i < width * height; i++) {
        if(objects[i] == BOX){
            return false;
        }
    }
    return true;
}