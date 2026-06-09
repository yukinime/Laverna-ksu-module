# Set lokasi source code ke folder utama
LOCAL_PATH := $(call my-dir)/..

# laverna_postfs
include $(CLEAR_VARS)
LOCAL_MODULE := laverna_postfs
LOCAL_SRC_FILES := laverna_postfs.cpp
LOCAL_LDLIBS := -llog
include $(BUILD_EXECUTABLE)

# laverna_svc
include $(CLEAR_VARS)
LOCAL_MODULE := laverna_svc
LOCAL_SRC_FILES := laverna_svc.cpp
LOCAL_LDLIBS := -llog
include $(BUILD_EXECUTABLE)

# laverna_susfs
include $(CLEAR_VARS)
LOCAL_MODULE := laverna_susfs
LOCAL_SRC_FILES := laverna_susfs.cpp
LOCAL_LDLIBS := -llog
include $(BUILD_EXECUTABLE)