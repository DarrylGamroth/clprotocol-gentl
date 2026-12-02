// SPDX-License-Identifier: MIT
/// @file

#include <GenTL.h>

namespace GenTL {
GC_ERROR unsupported_control_operation() noexcept;

// Export the ABI entry points for capabilities this control-only CTI lacks.
#define UNSUPPORTED(name, ...) GC_API name(__VA_ARGS__) { return unsupported_control_operation(); }

/// @brief Return the unsupported-operation status for GCRegisterEvent.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(GCRegisterEvent, EVENTSRC_HANDLE, EVENT_TYPE, EVENT_HANDLE *)
/// @brief Return the unsupported-operation status for GCUnregisterEvent.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(GCUnregisterEvent, EVENTSRC_HANDLE, EVENT_TYPE)
/// @brief Return the unsupported-operation status for EventGetData.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(EventGetData, EVENT_HANDLE, void *, size_t *, uint64_t)
/// @brief Return the unsupported-operation status for EventGetDataInfo.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(EventGetDataInfo, EVENT_HANDLE, const void *, size_t, EVENT_DATA_INFO_CMD, INFO_DATATYPE *, void *, size_t *)
/// @brief Return the unsupported-operation status for EventGetInfo.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(EventGetInfo, EVENT_HANDLE, EVENT_INFO_CMD, INFO_DATATYPE *, void *, size_t *)
/// @brief Return the unsupported-operation status for EventFlush.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(EventFlush, EVENT_HANDLE)
/// @brief Return the unsupported-operation status for EventKill.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(EventKill, EVENT_HANDLE)
/// @brief Return the unsupported-operation status for DSAnnounceBuffer.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(DSAnnounceBuffer, DS_HANDLE, void *, size_t, void *, BUFFER_HANDLE *)
/// @brief Return the unsupported-operation status for DSAllocAndAnnounceBuffer.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(DSAllocAndAnnounceBuffer, DS_HANDLE, size_t, void *, BUFFER_HANDLE *)
/// @brief Return the unsupported-operation status for DSFlushQueue.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(DSFlushQueue, DS_HANDLE, ACQ_QUEUE_TYPE)
/// @brief Return the unsupported-operation status for DSStartAcquisition.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(DSStartAcquisition, DS_HANDLE, ACQ_START_FLAGS, uint64_t)
/// @brief Return the unsupported-operation status for DSStopAcquisition.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(DSStopAcquisition, DS_HANDLE, ACQ_STOP_FLAGS)
/// @brief Return the unsupported-operation status for DSGetInfo.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(DSGetInfo, DS_HANDLE, STREAM_INFO_CMD, INFO_DATATYPE *, void *, size_t *)
/// @brief Return the unsupported-operation status for DSGetBufferID.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(DSGetBufferID, DS_HANDLE, uint32_t, BUFFER_HANDLE *)
/// @brief Return the unsupported-operation status for DSClose.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(DSClose, DS_HANDLE)
/// @brief Return the unsupported-operation status for DSRevokeBuffer.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(DSRevokeBuffer, DS_HANDLE, BUFFER_HANDLE, void **, void **)
/// @brief Return the unsupported-operation status for DSQueueBuffer.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(DSQueueBuffer, DS_HANDLE, BUFFER_HANDLE)
/// @brief Return the unsupported-operation status for DSGetBufferInfo.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(DSGetBufferInfo, DS_HANDLE, BUFFER_HANDLE, BUFFER_INFO_CMD, INFO_DATATYPE *, void *, size_t *)
/// @brief Return the unsupported-operation status for DSGetBufferChunkData.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(DSGetBufferChunkData, DS_HANDLE, BUFFER_HANDLE, SINGLE_CHUNK_DATA *, size_t *)
/// @brief Return the unsupported-operation status for DSGetParentDev.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(DSGetParentDev, DS_HANDLE, DEV_HANDLE *)
/// @brief Return the unsupported-operation status for DSGetNumBufferParts.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(DSGetNumBufferParts, DS_HANDLE, BUFFER_HANDLE, uint32_t *)
/// @brief Return the unsupported-operation status for DSGetBufferPartInfo.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(DSGetBufferPartInfo, DS_HANDLE, BUFFER_HANDLE, uint32_t, BUFFER_PART_INFO_CMD, INFO_DATATYPE *, void *, size_t *)
/// @brief Return the unsupported-operation status for DSAnnounceCompositeBuffer.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(DSAnnounceCompositeBuffer, DS_HANDLE, size_t, void **, size_t *, void *, BUFFER_HANDLE *)
/// @brief Return the unsupported-operation status for DSGetBufferInfoStacked.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(DSGetBufferInfoStacked, DS_HANDLE, BUFFER_HANDLE, DS_BUFFER_INFO_STACKED *, size_t)
/// @brief Return the unsupported-operation status for DSGetBufferPartInfoStacked.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(DSGetBufferPartInfoStacked, DS_HANDLE, BUFFER_HANDLE, DS_BUFFER_PART_INFO_STACKED *, size_t)
/// @brief Return the unsupported-operation status for DSGetNumFlows.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(DSGetNumFlows, DS_HANDLE, uint32_t *)
/// @brief Return the unsupported-operation status for DSGetFlowInfo.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(DSGetFlowInfo, DS_HANDLE, uint32_t, FLOW_INFO_CMD, INFO_DATATYPE *, void *, size_t *)
/// @brief Return the unsupported-operation status for DSGetNumBufferSegments.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(DSGetNumBufferSegments, DS_HANDLE, BUFFER_HANDLE, uint32_t *)
/// @brief Return the unsupported-operation status for DSGetBufferSegmentInfo.
/// @return GC_ERR_NOT_IMPLEMENTED when initialized, otherwise GC_ERR_NOT_INITIALIZED.
UNSUPPORTED(DSGetBufferSegmentInfo, DS_HANDLE, BUFFER_HANDLE, uint32_t, SEGMENT_INFO_CMD, INFO_DATATYPE *, void *, size_t *)
#undef UNSUPPORTED
} // namespace GenTL
