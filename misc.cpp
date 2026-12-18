#include "misc.h"

volatile int gpu_temp[MAX_GPU_NUM];

void update_temperature(void)
{
#if (ENABLE_NVML==1)
    static bool warnedDeviceCount = false;
    static bool warnedDevice[MAX_GPU_NUM] = {};

    unsigned int deviceCount;
    nvmlReturn_t ret = nvmlDeviceGetCount( &deviceCount );
    if( ret != NVML_SUCCESS )
    {
        if( !warnedDeviceCount )
        {
            fprintf(stderr, "WARNING: NVML failed to query device count: %s\n", nvmlErrorString(ret));
            warnedDeviceCount = true;
        }
        return;
    }

    unsigned int monitoredCount = (deviceCount > MAX_GPU_NUM) ? MAX_GPU_NUM : deviceCount;
    if (deviceCount > MAX_GPU_NUM) {
        fprintf(stderr, "WARNING: Found %u GPUs, but MAX_GPU_NUM is %u. Clamping to maximum supported.\n", deviceCount, MAX_GPU_NUM);
    }

    for( unsigned int devIdx = 0; devIdx < monitoredCount; ++devIdx )
    {
        nvmlDevice_t devHandle;
        ret = nvmlDeviceGetHandleByIndex( devIdx, &devHandle );
        if( ret != NVML_SUCCESS )
        {
            if( !warnedDevice[devIdx] )
            {
                fprintf(stderr, "WARNING: NVML failed to get handle for GPU %u: %s; skipping temperature update\n",
                        devIdx, nvmlErrorString(ret));
                warnedDevice[devIdx] = true;
            }
            continue;
        }

        unsigned int devTemperature = 0;
#if (NVML_API_VERSION >= 13)
        nvmlTemperature_t temperature = {nvmlTemperature_v1, NVML_TEMPERATURE_GPU};
        ret = nvmlDeviceGetTemperatureV( devHandle, &temperature );
        if( ret == NVML_SUCCESS )
            devTemperature = temperature.temperature;
#else
        ret = nvmlDeviceGetTemperature( devHandle, NVML_TEMPERATURE_GPU, &devTemperature );
#endif
        if( ret != NVML_SUCCESS )
        {
            if( !warnedDevice[devIdx] )
            {
                fprintf(stderr, "WARNING: NVML failed to read temperature for GPU %u: %s; skipping temperature update\n",
                        devIdx, nvmlErrorString(ret));
                warnedDevice[devIdx] = true;
            }
            continue;
        }

        gpu_temp[devIdx] = devTemperature;

        DEBUG_PRINTF("temperature updated: (gpu %d) %d \n", devIdx, devTemperature);
    }
#endif
}


void get_serial_number(unsigned int devIdx, char* serial)
{
#if (ENABLE_NVML==1)
    if( !nvml_initialized )
    {
        std::strncpy(
            serial,
            "unknown (NVML not initialized)",
            NVML_DEVICE_SERIAL_BUFFER_SIZE);
        serial[NVML_DEVICE_SERIAL_BUFFER_SIZE-1] = '\0';
        return;
    }
    try
    {
        nvmlDevice_t devHandle;
        NVML_CHECK(nvmlDeviceGetHandleByIndex( devIdx, &devHandle ));

        unsigned int serialLength = NVML_DEVICE_SERIAL_BUFFER_SIZE;
        NVML_CHECK(nvmlDeviceGetSerial( devHandle, serial, serialLength ));
    }
    catch(const std::runtime_error&)
    {
        std::strncpy(
            serial,
            "unknown (NVML runtime error)",
            NVML_DEVICE_SERIAL_BUFFER_SIZE);
        serial[NVML_DEVICE_SERIAL_BUFFER_SIZE-1] = '\0';
    }
#else
    (void)(devIdx);
    (void)(serial);
#endif
}


void
get_driver_info(char* info, unsigned int len)
{

    FILE* file = fopen(NV_DRIVER_VER_FILE, "r");
    if (file == NULL){
	PRINTF("Warning: Opening %s failed\n", NV_DRIVER_VER_FILE);
	info[0] = 0;
	return;
    }

    if ( fgets(info, len, file) == NULL){
	PRINTF("Warning: reading file failed\n");
	info[0] = 0;
	fclose(file);
	return;
    }
    fclose(file);

    PRINTF("%s", info);

    return;
}
