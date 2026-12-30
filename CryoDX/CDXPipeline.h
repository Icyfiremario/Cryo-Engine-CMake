#ifndef BDXPIPELINE_H
#define BDXPIPELINE_H

// CryoDX
#include "stdafx.h"
#include "CDXHelper.h"

using Microsoft::WRL::ComPtr;

class CDXPipeline
{
public:

    CDXPipeline();
    ~CDXPipeline();

private:

    ComPtr<ID3D12Device> device;

    bool useWarpDevice = false;

    void loadPipeline();

    _Use_decl_annotations_
    void getHardwareAdapter(IDXGIFactory1* pFactory, IDXGIAdapter1** ppAdapter, bool requestHighPerformanceAdapter = false);

};


#endif // BDXPIPELINE_H
