#include "engine/uCamera.h"

uOrthoCamera::MyDTI uOrthoCamera::DTI("uOrthoCamera", dtiOf<uCamera>(), sizeof(uOrthoCamera));

uOrthoCamera::~uOrthoCamera() {
}
