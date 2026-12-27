#include "test_support.h"
#include <ege/camera_capture.h>

int main()
{
    // This test never enumerates, opens or starts any capture device.
    EGE_CHECK_EQ(ege::hasCameraCaptureModule(), bool(EGE_TEST_CAMERA_COMPILED));
    ege::CameraCapture camera;
    EGE_CHECK(!camera.isOpened());
    EGE_CHECK(!camera.isStarted());
    if (ege::hasCameraCaptureModule()) {
        camera.setFrameSize(640, 480);
        camera.setFrameRate(30.0);
        EGE_CHECK(!camera.isOpened());
        EGE_CHECK(!camera.isStarted());
    }
    const auto sizes = camera.getDeviceSupportedResolutions();
    EGE_CHECK_EQ(sizes.count, 0);
    EGE_CHECK(sizes.info == nullptr);
    EGE_CHECK(!camera.grabFrame(0));
    camera.stop();
    EGE_CHECK(!camera.isStarted());
    camera.close();
    return ege_test::finish("native.camera_unopened");
}
