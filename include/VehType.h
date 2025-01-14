/**************************************************
     >Author: zarkdrd
     >Date: 2024-09-04 15:54:32
     >LastEditTime: 2024-09-11 11:00:25
     >LastEditors: zarkdrd
     >Description:
     >FilePath: /VehType_SC/include/VehType.h
**************************************************/
#ifndef _INCLUDE_VEHTYPE_H_
#define _INCLUDE_VEHTYPE_H_

#include <chrono>
#include <cmath>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <unistd.h> // For sleep()

#include "AIVehTypeMng.h"

#define AUTOUPLOAD 0x01
#define MANUALUPLOAD 0x02
class VehType
{
public:
    VehType();
    ~VehType();
    bool ReadConfig();                                             // 读配置文件
    bool Init();                                                   // 初始化
    bool Start();                                                  // 启动
    int DeviceOpen(unsigned char *Cmd, int CmdLen);                // 开关设备
    int VehTypeResultReport(VehType_Info info, int Mode);          // 车型结果上传
    int VehTypeManual(unsigned char *Cmd, int CmdLen);             // 手动处理车型结果
    int Communication(unsigned char *Oput, int OputLen, int Type); // 与车道软件通讯
    int HeartBeatReport();                                         // 心跳
    int Analysis(unsigned char *Cmd, int CmdLen);                  // 解析数据具体内容
    bool ServerReceiveCmd();                                       // 服务器接收数据
    void escape_data(const unsigned char *input, int length, unsigned char *output, int *out_length);
    void unescape_data(const unsigned char *input, int length, unsigned char *output, int *out_length);

public:
    class TcpServer *myTcpServer;

private:
    std::thread tcpserverThread;
    std::thread xiaoshentongThread;

public:
    int DeviceOpenFlag;   // 设备开关标志
    bool VehTypeHttpFlag; // 小神瞳系统的http服务器运行标志
};

extern VehType *myVehType; // 声明 extern 变量
extern bool isAutoUpload;  // 是否自动上传

void TcpServerThread(class VehType *myVehType);

#endif // !_INCLUDE_VEHTYPE_H_
