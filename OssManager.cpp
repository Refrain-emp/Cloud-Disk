#include "OssManager.h"

using namespace std;

// 初始化静态成员变量
OssManager* OssManager::instance = nullptr;
mutex OssManager::m_mutex;

OssManager* OssManager::get_instance()
{   
    // 第一次检查：如果实例已经存在，直接返回
    if (instance == nullptr)
    {
        lock_guard<mutex> lock(m_mutex);
        // 第二次检查：防止在多线程环境下重复创建实例
        if (instance == nullptr)
        {
            instance = new OssManager();
        }
    }
    return instance;
}

void OssManager::destroy_instance() 
{
    lock_guard<mutex> lock(m_mutex);
    if (instance != nullptr) 
    {
        delete instance;
        instance = nullptr;
        AlibabaCloud::OSS::ShutdownSdk(); // 释放SDK资源
    }
}

OssManager::OssManager()
{
    // 1. 初始化SDK
    AlibabaCloud::OSS::InitializeSdk(); 

    const char* ak = std::getenv("OSS_ACCESS_KEY_ID");
    const char* sk = std::getenv("OSS_ACCESS_KEY_SECRET");
    const char* endpoint = std::getenv("OSS_ENDPOINT");
    const char* region = std::getenv("OSS_REGION");

    // 检查必要的环境变量是否已设置
    if (!ak || !sk || !endpoint || !region) {
        std::cerr << "[ERROR] OSS environment variables not set. Please set:\n"
                  << "  OSS_ACCESS_KEY_ID\n"
                  << "  OSS_ACCESS_KEY_SECRET\n"
                  << "  OSS_ENDPOINT\n"
                  << "  OSS_REGION_NAME\n";
    }
    AlibabaCloud::OSS::ClientConfiguration conf;
    m_client = std::make_unique<AlibabaCloud::OSS::OssClient>(endpoint, ak, sk, conf);
            
    m_client->SetRegion(region);
}

bool OssManager::upload_object(const string& bucket, const string& object, const string& file) // 上传文件
{
    auto outcome = m_client->PutObject(bucket, object, file);
    return outcome.isSuccess(); 
}

bool OssManager::upload_object(const string& bucket, const string& object, std::shared_ptr<std::iostream> content)
{
    auto outcome = m_client->PutObject(bucket, object, content);
    return outcome.isSuccess();
}