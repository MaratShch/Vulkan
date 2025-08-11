#include <vulkan/vulkan.h>
#include <iostream>
#include <vector>
#include <stdexcept>
#include <cstdlib>

inline void ListDeviceExtensions (const VkPhysicalDevice& physicalDevice)
{
    uint32_t count = 0u;
    vkEnumerateDeviceExtensionProperties(physicalDevice, nullptr, &count, nullptr);
    std::vector<VkExtensionProperties> exts(count);
    vkEnumerateDeviceExtensionProperties(physicalDevice, nullptr, &count, exts.data());
	
    std::cout << "Device supports " << count << " extensions:\n";
    for (const auto& e : exts)
	{
        std::cout << "  " << e.extensionName << "\n";
    }
	
	return;
}


int main (int argc, char** argv, char** env)
{
    // Initialize Vulkan instance
    VkApplicationInfo appInfo{};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName = "Vulkan Feature Checker";
    appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.pEngineName = "No Engine";
    appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.apiVersion = VK_API_VERSION_1_0;

    VkInstanceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo = &appInfo;

    VkInstance instance;
    if (vkCreateInstance(&createInfo, nullptr, &instance) != VK_SUCCESS)
	{
        std::cerr << "Failed to create Vulkan instance\n";
        return -1;
    }

    // Enumerate physical devices
    uint32_t deviceCount = 0;
    vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);
    if (deviceCount == 0)
	{
        std::cerr << "No Vulkan-supported GPUs found\n";
        vkDestroyInstance(instance, nullptr);
        return -1;
    }

    std::vector<VkPhysicalDevice> devices(deviceCount);
    vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data());

    // Call your function for each device
    for (const auto& device : devices)
	{
        VkPhysicalDeviceProperties props{};
        vkGetPhysicalDeviceProperties(device, &props);
        
        std::cout << "GPU: " << props.deviceName << std::endl;
        std::cout << " Highest Vulkan API version supported by the device: " << VK_VERSION_MAJOR(props.apiVersion) << 
        "." << VK_VERSION_MINOR(props.apiVersion) << "." << VK_VERSION_PATCH(props.apiVersion) << std::endl;
        ListDeviceExtensions(device);
    }

    vkDestroyInstance(instance, nullptr);
    return 0;
}