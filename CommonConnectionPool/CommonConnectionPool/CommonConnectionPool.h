#pragma once
#include <string>
#include <queue>
#include <mutex>
#include <iostream>
#include <atomic>
#include <thread>
#include <condition_variable>
#include <memory>
#include <functional>
using namespace std;
#include "Connection.h"

/*
实现连接池功能模块
*/

class ConnectionPool
{
public:
	//获取连接池对象实例
	static ConnectionPool* getConmectionPoll();

	//给外部提供接口，从连接池中获取一个可用的空闲连接
	shared_ptr<Connection> getConnection();


private:
	ConnectionPool(); //单例1  构造函数私有化

	//运行在独立的线程中，负责生成新连接
	void produceConnectionTask();

	//启动一个新的线程，扫描超过maxIdleTime时间多余的空闲连接，对其进行回收
	void scannerConnectionTask();


	bool loadConfigFile();  //从配置文件中加载配置项

	string _ip; // mysql的IP地址
	unsigned short _port; //MySQL的端口号
	string _username;  //MySQL的用户名
	string _password;  //MySQL的密码
	string _dbname; //连接到数据库名称
	int  _initSize;  // 连接池的初始连接量  
	int _maxSize;  //连接池的最大连接量
	int _maxIdleTime;  //连接池的最大空闲时间
	int _connectionTimeout;  //连接池的连接超时时间

	queue<Connection*> _connectionQue; //存储MySQL连接的队列
	mutex _queueMutex;  //连接队列的线程安全的互斥锁
	atomic_int _connectionCnt;  //记录连接锁创建的connection总数量
	condition_variable cv;  //设置条件变量，用于连接生产线程和消费线程通信

};