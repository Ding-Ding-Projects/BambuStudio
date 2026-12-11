cmake_minimum_required(VERSION 3.13)
project(libslic3r_gui)

include(PrecompiledHeader)

set(SLIC3R_GUI_SOURCES
    pchheader.cpp
    pchheader.hpp
    GUI/Printer/PrinterFileSystem.cpp
    GUI/Printer/PrinterFileSystem.h
    GUI/Printer/LiveViewTrackContext.cpp
    GUI/Printer/LiveViewTrackContext.h
    GUI/Widgets/AnimaController.hpp
    GUI/Widgets/AnimaController.cpp
    GUI/Widgets/AxisCtrlButton.cpp
    GUI/Widgets/AxisCtrlButton.hpp
    GUI/Widgets/Button.cpp
    GUI/Widgets/Button.hpp
    GUI/Widgets/NozzleChipButton.cpp
    GUI/Widgets/NozzleChipButton.hpp
    GUI/Widgets/CheckBox.cpp
    GUI/Widgets/CheckBox.hpp
    GUI/Widgets/RadioBox.hpp
    GUI/Widgets/RadioBox.cpp
    GUI/Widgets/ProgressDialog.hpp
    GUI/Widgets/ProgressDialog.cpp
    GUI/Widgets/RoundedRectangle.hpp
    GUI/Widgets/RoundedRectangle.cpp
    GUI/Widgets/BreathingDot.hpp
    GUI/Widgets/BreathingDot.cpp
    GUI/Widgets/ComboBox.cpp
    GUI/Widgets/ComboBox.hpp
    GUI/Widgets/SideButton.hpp
    GUI/Widgets/SideButton.cpp
    GUI/Widgets/SideMenuPopup.hpp
    GUI/Widgets/SideMenuPopup.cpp
    GUI/Widgets/DropDown.cpp
    GUI/Widgets/DropDown.hpp
    GUI/Widgets/PopupWindow.cpp
    GUI/Widgets/PopupWindow.hpp
    GUI/Widgets/Label.cpp
    GUI/Widgets/Label.hpp
    GUI/Widgets/LabelGrowWithWrap.hpp
    GUI/Widgets/LinkLabel.cpp
    GUI/Widgets/LinkLabel.hpp
    GUI/Widgets/RichTextLabel.cpp
    GUI/Widgets/RichTextLabel.hpp
    GUI/Widgets/Scrollbar.cpp
    GUI/Widgets/Scrollbar.hpp
    GUI/Widgets/ScrolledWindow.cpp
    GUI/Widgets/ScrolledWindow.hpp
    GUI/Widgets/StaticBox.cpp
    GUI/Widgets/StaticBox.hpp
    GUI/Widgets/StaticGroup.cpp
    GUI/Widgets/StaticGroup.hpp
    GUI/Widgets/ImageSwitchButton.cpp
    GUI/Widgets/ImageSwitchButton.hpp
    GUI/Widgets/NozzleVariantSwitcher.cpp
    GUI/Widgets/NozzleVariantSwitcher.hpp
    GUI/Widgets/SwitchButton.cpp
    GUI/Widgets/SwitchButton.hpp
    GUI/Widgets/SpinInput.cpp
    GUI/Widgets/SpinInput.hpp
    GUI/Widgets/StaticLine.cpp
    GUI/Widgets/StaticLine.hpp
    GUI/Widgets/StateColor.cpp
    GUI/Widgets/StateColor.hpp
    GUI/Widgets/StateHandler.cpp
    GUI/Widgets/StateHandler.hpp
    GUI/Widgets/TabCtrl.cpp
    GUI/Widgets/TabCtrl.hpp
    GUI/Widgets/TextTabbar.cpp
    GUI/Widgets/TextTabbar.hpp
    GUI/Widgets/TextInput.cpp
    GUI/Widgets/TextInput.hpp
    GUI/Bulk/BulkSelection.hpp
    GUI/Bulk/BulkRenamePattern.hpp
    GUI/Bulk/BulkActionPlan.hpp
    GUI/Bulk/BulkActionPreviewDialog.cpp
    GUI/Bulk/BulkActionPreviewDialog.hpp
    GUI/Bulk/BulkRenameDialog.cpp
    GUI/Bulk/BulkRenameDialog.hpp
    GUI/Widgets/TempInput.cpp
    GUI/Widgets/TempInput.hpp
    GUI/Widgets/AMSControl.cpp
    GUI/Widgets/AMSControl.hpp
    GUI/Widgets/AMSItem.cpp
    GUI/Widgets/AMSItem.hpp
    GUI/Widgets/FilamentView.cpp
    GUI/Widgets/FilamentView.hpp
    GUI/Widgets/AmsSlotPopup.cpp
    GUI/Widgets/AmsSlotPopup.hpp
    GUI/Widgets/IconView.cpp
    GUI/Widgets/IconView.hpp
    GUI/Widgets/MappingRow.cpp
    GUI/Widgets/MappingRow.hpp
    GUI/Widgets/PillView.cpp
    GUI/Widgets/PillView.hpp
    GUI/Widgets/Tag.cpp
    GUI/Widgets/Tag.hpp
    GUI/SyncAmsDialog.cpp
    GUI/SyncAmsDialog.hpp
    GUI/ModelPreview.cpp
    GUI/ModelPreview.hpp
    GUI/Widgets/FilamentLoad.cpp
    GUI/Widgets/FilamentLoad.hpp
    GUI/Widgets/FanControl.cpp
    GUI/Widgets/FanControl.hpp
    GUI/Widgets/StepCtrl.cpp
    GUI/Widgets/StepCtrl.hpp
    GUI/Widgets/wgtCircleItem.cpp
    GUI/Widgets/wgtCircleItem.hpp
    GUI/Widgets/ProgressBar.cpp
    GUI/Widgets/ProgressBar.hpp
    GUI/Widgets/SideTools.cpp
    GUI/Widgets/SideTools.hpp
    GUI/Widgets/WebView.cpp
    GUI/Widgets/WebView.hpp
    GUI/Widgets/WebViewTraceLogger.cpp
    GUI/Widgets/WebViewTraceLogger.hpp
    GUI/Widgets/WebViewWatcher.cpp
    GUI/Widgets/WebViewWatcher.hpp
    GUI/DeviceWeb/DeviceWebHealth.cpp
    GUI/DeviceWeb/DeviceWebHealth.hpp
    GUI/Widgets/ErrorMsgStaticText.cpp
    GUI/Widgets/ErrorMsgStaticText.hpp
    GUI/Widgets/MultiNozzleSync.hpp
    GUI/Widgets/MultiNozzleSync.cpp
    GUI/Widgets/SyncMachineInfoDialog.hpp
    GUI/Widgets/SyncMachineInfoDialog.cpp
    GUI/Widgets/SyncPresetWithPrinterDialog.hpp
    GUI/Widgets/SyncPresetWithPrinterDialog.cpp
    GUI/Widgets/NozzleSettingsListDialog.hpp
    GUI/Widgets/NozzleSettingsListDialog.cpp
    GUI/Widgets/NozzleSettingsCardDialog.hpp
    GUI/Widgets/NozzleSettingsCardDialog.cpp
    GUI/Widgets/NozzleAmsRow.hpp
    GUI/Widgets/NozzleAmsRow.cpp
    GUI/Widgets/NozzleDetailPopup.hpp
    GUI/Widgets/NozzleDetailPopup.cpp
    GUI/Widgets/RoundedPopupWindow.hpp
    GUI/Widgets/RoundedPopupWindow.cpp
    GUI/Widgets/CascadeMenu.hpp
    GUI/Widgets/CascadeMenu.cpp
    GUI/MixedFilamentDialog.cpp
    GUI/MixedFilamentDialog.hpp
    GUI/MixingKitsHelpDialog.cpp
    GUI/MixingKitsHelpDialog.hpp
    GUI/MixSupplementFilamentDialog.cpp
    GUI/MixSupplementFilamentDialog.hpp
    GUI/ColorDecomposeSupport.cpp
    GUI/ColorDecomposeSupport.hpp
    GUI/GradientCurveEditor.cpp
    GUI/GradientCurveEditor.hpp
    GUI/AboutDialog.cpp
    GUI/AboutDialog.hpp
    GUI/NetworkTestDialog.cpp
    GUI/NetworkTestDialog.hpp
    GUI/AuxiliaryDialog.cpp
    GUI/AuxiliaryDialog.hpp
    GUI/Auxiliary.cpp
    GUI/Auxiliary.hpp
    GUI/DailyTips.cpp
    GUI/DailyTips.hpp
    GUI/EncodedFilament.hpp
    GUI/EncodedFilament.cpp
    GUI/Project.cpp
    GUI/Project.hpp
    GUI/BackgroundSlicingProcess.cpp
    GUI/BackgroundSlicingProcess.hpp
    GUI/BitmapCache.cpp
    GUI/BitmapCache.hpp
    GUI/ImageGrid.cpp
    GUI/ImageGrid.h
    GUI/3DScene.cpp
    GUI/3DScene.hpp
    GUI/format.hpp
    GUI/GLShadersManager.hpp
    GUI/GLShadersManager.cpp
    GUI/GLShader.cpp
    GUI/GLShader.hpp
    GUI/GLCanvas3D.hpp
    GUI/GLCanvas3D.cpp
    GUI/GLEnums.hpp
    GUI/MP4/PBOReader.hpp
    GUI/MP4/PBOReader.cpp
    GUI/MP4/Mp4Recorder.hpp
    GUI/MP4/Mp4Recorder.cpp
    GUI/MP4/minimp4_impl.c
    GUI/MP4/minih264_impl.c
    GUI/OpenGLManager.hpp
    GUI/OpenGLManager.cpp
    GUI/Selection.hpp
    GUI/Selection.cpp
    GUI/SliceMotion.cpp
    GUI/SlicingProgressNotification.cpp
    GUI/SlicingProgressNotification.hpp
    GUI/Gizmos/GLGizmosManager.cpp
    GUI/Gizmos/GLGizmosManager.hpp
    GUI/Gizmos/GLGizmosCommon.cpp
    GUI/Gizmos/GLGizmosCommon.hpp
    GUI/Gizmos/FacetPicker.cpp
    GUI/Gizmos/FacetPicker.hpp
    GUI/Gizmos/GLGizmoBase.cpp
    GUI/Gizmos/GLGizmoBase.hpp
    GUI/Gizmos/GLGizmoMove.cpp
    GUI/Gizmos/GLGizmoMove.hpp
    GUI/Gizmos/GLGizmoRotate.cpp
    GUI/Gizmos/GLGizmoRotate.hpp
    GUI/Gizmos/GLGizmoScale.cpp
    GUI/Gizmos/GLGizmoScale.hpp
    GUI/Gizmos/GLGizmoSlaSupports.cpp
    GUI/Gizmos/GLGizmoSlaSupports.hpp
    GUI/Gizmos/GLGizmoFdmSupports.cpp
    GUI/Gizmos/GLGizmoFdmSupports.hpp
    GUI/Gizmos/GLGizmoFlatten.cpp
    GUI/Gizmos/GLGizmoFlatten.hpp
    GUI/Gizmos/GLGizmoAdvancedCut.cpp
    GUI/Gizmos/GLGizmoAdvancedCut.hpp
    GUI/Gizmos/GLGizmoHollow.cpp
    GUI/Gizmos/GLGizmoHollow.hpp
    GUI/Gizmos/GLGizmoPainterBase.cpp
    GUI/Gizmos/GLGizmoPainterBase.hpp
    GUI/Gizmos/GLGizmoSimplify.cpp
    GUI/Gizmos/GLGizmoSimplify.hpp
    GUI/Gizmos/GLGizmoSimplifyDialog.cpp
    GUI/Gizmos/GLGizmoSimplifyDialog.hpp
    GUI/Gizmos/GLGizmoMmuSegmentation.cpp
    GUI/Gizmos/GLGizmoMmuSegmentation.hpp
    GUI/Gizmos/GLGizmoFuzzySkin.cpp
    GUI/Gizmos/GLGizmoFuzzySkin.hpp
    GUI/Gizmos/GLGizmoFaceDetector.cpp
    GUI/Gizmos/GLGizmoFaceDetector.hpp
    GUI/Gizmos/GLGizmoMeasure.cpp
    GUI/Gizmos/GLGizmoMeasure.hpp
    GUI/Gizmos/GLGizmoBrimEars.cpp
    GUI/Gizmos/GLGizmoBrimEars.hpp
    GUI/Gizmos/GLGizmoAssembly.cpp
    GUI/Gizmos/GLGizmoAssembly.hpp
    GUI/Gizmos/GLGizmoSeam.cpp
    GUI/Gizmos/GLGizmoSeam.hpp
    GUI/Gizmos/GLGizmoText.cpp
    GUI/Gizmos/GLGizmoText.hpp
    GUI/Gizmos/GLGizmoSVG.cpp
    GUI/Gizmos/GLGizmoSVG.hpp
    GUI/Gizmos/GLGizmoMeshBoolean.cpp
    GUI/Gizmos/GLGizmoMeshBoolean.hpp
    GUI/UIHelpers/MeshBooleanUI.cpp
    GUI/UIHelpers/MeshBooleanUI.hpp
    GUI/UIHelpers/TextEllipsis.cpp
    GUI/UIHelpers/TextEllipsis.hpp
    GUI/UIHelpers/ImGuiFilamentWidgets.cpp
    GUI/UIHelpers/ImGuiFilamentWidgets.hpp
    GUI/GLSelectionRectangle.cpp
    GUI/GLSelectionRectangle.hpp
    GUI/Gizmos/GizmoObjectManipulation.cpp
    GUI/Gizmos/GizmoObjectManipulation.hpp
    GUI/Gizmos/GLGizmoAlignment.cpp
    GUI/Gizmos/GLGizmoAlignment.hpp
    GUI/GLModel.hpp
    GUI/GLModel.cpp
    GUI/GLTexture.hpp
    GUI/GLTexture.cpp
    GUI/GLToolbar.hpp
    GUI/GLToolbar.cpp
    GUI/GuiColor.cpp
    GUI/GuiColor.hpp
    GUI/IMToolbar.hpp
    GUI/IMToolbar.cpp
    GUI/GCodeViewer.hpp
    GUI/GCodeViewer.cpp
    GUI/ImageDPIFrame.cpp
    GUI/ImageDPIFrame.hpp
    GUI/SettingsDraftUndo.cpp
    GUI/SettingsDraftStore.cpp
    GUI/SettingsDraftPanel.cpp
    GUI/Preferences.cpp
    GUI/Preferences.hpp
    GUI/AMSSetting.cpp
    GUI/AMSSetting.hpp
    GUI/AMSDryControl.cpp
    GUI/AMSDryControl.hpp
    GUI/AMSMaterialsSetting.cpp
    GUI/AMSMaterialsSetting.hpp
    GUI/AMSNewFilamentDialogs.cpp
    GUI/AMSNewFilamentDialogs.hpp
    GUI/FilamentSelectDialog.cpp
    GUI/FilamentSelectDialog.hpp
    GUI/ExtrusionCalibration.cpp
    GUI/ExtrusionCalibration.hpp
    GUI/PresetHints.cpp
    GUI/PresetHints.hpp
    GUI/GUI.cpp
    GUI/GUI.hpp
    GUI/GUI_Init.cpp
    GUI/GUI_Init.hpp
    GUI/GUI_Preview.cpp
    GUI/GUI_Preview.hpp
    GUI/AutomationBridge.cpp
    GUI/AutomationBridge.hpp
    GUI/GUI_App.cpp
    GUI/GUI_App.hpp
    GUI/GUI_Utils.cpp
    GUI/GUI_Utils.hpp
    GUI/I18N.cpp
    GUI/I18N.hpp
    GUI/IconManager.cpp
    GUI/IconManager.hpp
    GUI/MainFrame.cpp
    GUI/MainFrame.hpp
    GUI/WorkflowPrintPanel.cpp
    GUI/WorkflowPrintPanel.hpp
    GUI/WorkflowPrintState.hpp
    GUI/BBLTopbar.cpp
    GUI/BBLTopbar.hpp
    GUI/BedShapeDialog.cpp
    GUI/BedShapeDialog.hpp
    GUI/Plater.cpp
    GUI/Plater.hpp
    GUI/PositionConfigImport.cpp
    GUI/PositionConfigImport.hpp
    GUI/PartPlate.cpp
    GUI/PartPlate.hpp
    GUI/WipeTowerPlacement.cpp
    GUI/WipeTowerPlacement.hpp
    GUI/UserNotification.cpp
    GUI/UserNotification.hpp
    GUI/PresetComboBoxes.hpp
    GUI/PresetComboBoxes.cpp
    GUI/BitmapComboBox.hpp
    GUI/BitmapComboBox.cpp
    GUI/SavePresetDialog.hpp
    GUI/SavePresetDialog.cpp
    GUI/GUI_Colors.hpp
    GUI/GUI_Colors.cpp
    GUI/GUI_Factories.cpp
    GUI/GUI_Factories.hpp
    GUI/GUI_ObjectList.cpp
    GUI/GUI_ObjectList.hpp
    GUI/GUI_ObjectLayers.cpp
    GUI/GUI_ObjectLayers.hpp
    GUI/GUI_AuxiliaryList.cpp
    GUI/GUI_AuxiliaryList.hpp
    GUI/GUI_ObjectSettings.cpp
    GUI/GUI_ObjectSettings.hpp
    GUI/GUI_ObjectTable.cpp
    GUI/GUI_ObjectTable.hpp
    GUI/GUI_ObjectTableSettings.cpp
    GUI/GUI_ObjectTableSettings.hpp
    GUI/MeshUtils.cpp
    GUI/MeshUtils.hpp
    GUI/TickCode.cpp
    GUI/TickCode.hpp
    GUI/Tab.cpp
    GUI/Tab.hpp
    GUI/SupportComboAdvisor.cpp
    GUI/SupportComboAdvisor.hpp
    GUI/ParamsDialog.cpp
    GUI/ParamsDialog.hpp
    GUI/ParamsPanel.cpp
    GUI/ParamsPanel.hpp
    GUI/PrintHostDialogs.cpp
    GUI/PrintHostDialogs.hpp
    GUI/AmsWidgets.cpp
    GUI/AmsWidgets.hpp
    GUI/MediaFilePanel.cpp
    GUI/MediaFilePanel.h
    GUI/MediaPlayCtrl.cpp
    GUI/MediaPlayCtrl.h
    GUI/MonitorBasePanel.cpp
    GUI/MonitorBasePanel.h
    GUI/UpgradePanel.cpp
    GUI/UpgradePanel.hpp
    GUI/HintNotification.hpp
    GUI/HintNotification.cpp
    GUI/HMSPanel.hpp
    GUI/HMSPanel.cpp
    GUI/PrintQueueManager.hpp
    GUI/PrintQueueManager.cpp
    GUI/QueuePrintContext.hpp
    GUI/QueuePrintController.hpp
    GUI/QueuePrintController.cpp
    GUI/MonitorPage.cpp
    GUI/MonitorPage.hpp
    GUI/StatusPanel.cpp
    GUI/StatusPanel.hpp
    GUI/ThermalPreconditioningDialog.cpp
    GUI/ThermalPreconditioningDialog.hpp
    GUI/HMS.hpp
    GUI/HMS.cpp
    GUI/SliceInfoPanel.cpp
    GUI/SliceInfoPanel.hpp
    GUI/CameraPopup.cpp
    GUI/CameraPopup.hpp
    GUI/DeviceOperationsTooltip.cpp
    GUI/DeviceOperationsTooltip.hpp
    GUI/Monitor.cpp
    GUI/Monitor.hpp
    GUI/WebViewDialog.cpp
    GUI/WebViewDialog.hpp
    GUI/WebViewSecurity.hpp
    GUI/PrinterWebView.cpp
    GUI/PrinterWebView.hpp
    GUI/WebDownPluginDlg.hpp
    GUI/WebDownPluginDlg.cpp
    GUI/WebGuideDialog.hpp
    GUI/WebGuideDialog.cpp
    GUI/FirstRunFunnyDisclosure.hpp
    GUI/UxProgramTermsDialog.hpp
    GUI/UxProgramTermsDialog.cpp
    GUI/WebUserLoginDialog.cpp
    GUI/WebUserLoginDialog.hpp
    GUI/ConfigManipulation.cpp
    GUI/ConfigManipulation.hpp
    GUI/Field.cpp
    GUI/Field.hpp
    GUI/DragDropPanel.cpp
    GUI/DragDropPanel.hpp
    GUI/CapsuleButton.cpp
    GUI/CapsuleButton.hpp
    GUI/FilamentMapPanel.cpp
    GUI/FilamentMapPanel.hpp
    GUI/FilamentMapDialog.cpp
    GUI/FilamentMapDialog.hpp
    GUI/OptionsGroup.cpp
    GUI/OptionsGroup.hpp
    GUI/OG_CustomCtrl.cpp
    GUI/SettingContextMenu.cpp
    GUI/SettingContextMenu.hpp
    GUI/OG_CustomCtrl.hpp
    GUI/MarkdownTip.cpp
    GUI/MarkdownTip.hpp
    GUI/ParamTooltip.cpp
    GUI/ParamTooltip.hpp
    GUI/WindowShadow.cpp
    GUI/WindowShadow.hpp
    GUI/2DBed.cpp
    GUI/2DBed.hpp
    GUI/3DBed.cpp
    GUI/3DBed.hpp
    GUI/Camera.cpp
    GUI/Camera.hpp
    GUI/Overview/AssemblyPdfExportDialog.cpp
    GUI/Overview/AssemblyPdfExportDialog.hpp
    GUI/Overview/AssemblyExportProgressWindow.cpp
    GUI/Overview/AssemblyExportProgressWindow.hpp
    GUI/Overview/TinyExportMardDown.cpp
    GUI/Overview/TinyExportMardDown.hpp
    GUI/Overview/AssemblyStepsUtils.cpp
    GUI/Overview/AssemblyStepsUtilsImgui.cpp
    GUI/Overview/AssemblyStepsUtils.hpp
    GUI/Overview/AssemblyStepsUtilsInternal.hpp
    GUI/Overview/OverviewUtils.cpp
    GUI/Overview/OverviewUtils.hpp
    GUI/CameraUtils.cpp
    GUI/CameraUtils.hpp
    GUI/wxExtensions.cpp
    GUI/wxExtensions.hpp
    GUI/TextureImportDialog.hpp
    GUI/TextureImportDialog.cpp
    GUI/MixingKitsHelpDialog.hpp
    GUI/MixingKitsHelpDialog.cpp
    GUI/TextureImportUi.hpp
    GUI/TextureImportUi.cpp
    GUI/TextureImportPopupDismiss.hpp
    GUI/TextureImportPopupDismiss.cpp
    GUI/FilamentPickerDialog.cpp
    GUI/FilamentPickerDialog.hpp
    GUI/FilamentBitmapUtils.cpp
    GUI/FilamentBitmapUtils.hpp
    GUI/WipeTowerDialog.cpp
    GUI/WipeTowerDialog.hpp
    GUI/RemovableDriveManager.cpp
    GUI/RemovableDriveManager.hpp
    GUI/SendSystemInfoDialog.cpp
    GUI/SendSystemInfoDialog.hpp
    GUI/StepMeshDialog.cpp
    GUI/StepMeshDialog.hpp
    GUI/BaseTransparentDPIFrame.cpp
    GUI/BaseTransparentDPIFrame.hpp
    GUI/SyncAmsToasts.cpp
    GUI/SyncAmsToasts.hpp
    GUI/SurfaceDrag.cpp
    GUI/SurfaceDrag.hpp
    GUI/TextLines.cpp
    GUI/TextLines.hpp
    GUI/PlateSettingsDialog.cpp
    GUI/PlateSettingsDialog.hpp
    GUI/PlateMoveDialog.cpp
    GUI/PlateMoveDialog.hpp
    GUI/ImGuiWrapper.hpp
    GUI/ImGuiWrapper.cpp
    GUI/ImageMessageDialog.hpp
    GUI/ImageMessageDialog.cpp
    GUI/DeviceManager.hpp
    GUI/DeviceManager.cpp
    GUI/DeviceErrorDialog.hpp
    GUI/DeviceErrorDialog.cpp
    GUI/UserManager.hpp
    GUI/UserManager.cpp
    GUI/HttpServer.hpp
    GUI/HttpServer.cpp
    GUI/TicketLoginGuard.hpp
    Config/Snapshot.cpp
    Config/Snapshot.hpp
    Config/Version.cpp
    Config/Version.hpp
    Utils/ASCIIFolding.cpp
    Utils/ASCIIFolding.hpp
    GUI/ConfigWizard.cpp
    GUI/ConfigWizard.hpp
    GUI/ConnectPrinter.cpp
    GUI/ConnectPrinter.hpp
    GUI/ConfigWizard_private.hpp
    GUI/MsgDialog.cpp
    GUI/MsgDialog.hpp
    GUI/AlertDialog.cpp
    GUI/AlertDialog.hpp
    GUI/DownloadProgressDialog.hpp
    GUI/DownloadProgressDialog.cpp
    GUI/UpdateDialogs.cpp
    GUI/UpdateDialogs.hpp
    GUI/Jobs/Job.hpp
    GUI/Jobs/Job.cpp
    GUI/Jobs/ImportJob.hpp
    GUI/Jobs/ImportJob.cpp
    GUI/Jobs/JobNew.hpp
    GUI/Jobs/Worker.hpp
    GUI/Jobs/BoostThreadWorker.hpp
    GUI/Jobs/BoostThreadWorker.cpp
    GUI/Jobs/BusyCursorJob.hpp
    GUI/Jobs/ThreadSafeQueue.hpp
    GUI/Jobs/PlaterWorker.hpp
    GUI/Jobs/EmbossJob.cpp
    GUI/Jobs/EmbossJob.hpp
    GUI/Jobs/PlaterJob.hpp
    GUI/Jobs/PlaterJob.cpp
    GUI/Jobs/UpgradeNetworkJob.hpp
    GUI/Jobs/UpgradeNetworkJob.cpp
    GUI/Jobs/ArrangeJob.hpp
    GUI/Jobs/ArrangeJob.cpp
    GUI/Jobs/CreateFontNameImageJob.cpp
    GUI/Jobs/CreateFontNameImageJob.hpp
    GUI/Jobs/CreateFontStyleImagesJob.cpp
    GUI/Jobs/CreateFontStyleImagesJob.hpp
    GUI/Jobs/OrientJob.hpp
    GUI/Jobs/OrientJob.cpp
    GUI/Jobs/RotoptimizeJob.hpp
    GUI/Jobs/RotoptimizeJob.cpp
    GUI/Jobs/FillBedJob.hpp
    GUI/Jobs/FillBedJob.cpp
    GUI/Jobs/SLAImportJob.hpp
    GUI/Jobs/SLAImportJob.cpp
    GUI/Jobs/ProgressIndicator.hpp
    GUI/Jobs/PrintJob.hpp
    GUI/Jobs/PrintJob.cpp
    GUI/Jobs/SendJob.hpp
    GUI/Jobs/SendJob.cpp
    GUI/Jobs/BindJob.hpp
    GUI/Jobs/BindJob.cpp
    GUI/Jobs/NotificationProgressIndicator.hpp
    GUI/Jobs/NotificationProgressIndicator.cpp
    GUI/Jobs/BooleanOperationJob.hpp
    GUI/Jobs/BooleanOperationJob.cpp
    GUI/PhysicalPrinterDialog.hpp
    GUI/PhysicalPrinterDialog.cpp
    GUI/ProgressStatusBar.hpp
    GUI/ProgressStatusBar.cpp
    GUI/BBLStatusBar.hpp
    GUI/BBLStatusBar.cpp
    GUI/BBLStatusBarSend.hpp
    GUI/BBLStatusBarSend.cpp
    GUI/BBLStatusBarPrint.hpp
    GUI/BBLStatusBarPrint.cpp
    GUI/BBLStatusBarBind.hpp
    GUI/BBLStatusBarBind.cpp
    GUI/Mouse3DController.cpp
    GUI/Mouse3DController.hpp
    GUI/IMSlider.cpp
    GUI/IMSlider.hpp
    GUI/IMSlider_Utils.hpp
    GUI/Notebook.cpp
    GUI/Notebook.hpp
    GUI/TabButton.cpp
    GUI/TabButton.hpp
    GUI/Tabbook.cpp
    GUI/Tabbook.hpp
    GUI/ObjectDataViewModel.cpp
    GUI/ObjectDataViewModel.hpp
    GUI/AuxiliaryDataViewModel.cpp
    GUI/AuxiliaryDataViewModel.hpp
    GUI/InstanceCheck.cpp
    GUI/InstanceCheck.hpp
    GUI/Search.cpp
    GUI/Search.hpp
    GUI/FilamentGroupPopup.hpp
    GUI/FilamentGroupPopup.cpp
    GUI/FilamentNozzlePopup.hpp
    GUI/FilamentNozzlePopup.cpp
    GUI/NotificationManager.cpp
    GUI/NotificationManager.hpp
    GUI/UnsavedChangesDialog.cpp
    GUI/UnsavedChangesDialog.hpp
    GUI/UserPresetsDialog.cpp
    GUI/UserPresetsDialog.hpp
    GUI/ExtraRenderers.cpp
    GUI/ExtraRenderers.hpp
    GUI/ProjectDirtyStateManager.hpp
    GUI/ProjectDirtyStateManager.cpp
    GUI/DesktopIntegrationDialog.cpp
    GUI/DesktopIntegrationDialog.hpp
    GUI/DragCanvas.cpp
    GUI/DragCanvas.hpp
    GUI/DualNozzleView.cpp
    GUI/DualNozzleView.hpp
    GUI/ExtruderPanel.cpp
    GUI/ExtruderPanel.hpp
    GUI/ExtruderPanelGroup.cpp
    GUI/ExtruderPanelGroup.hpp
    GUI/ExtruderHelpers.cpp
    GUI/ExtruderHelpers.hpp
    GUI/NozzleSetupTelemetry.cpp
    GUI/NozzleSetupTelemetry.hpp
    GUI/PublishDialog.cpp
    GUI/PublishDialog.hpp
    GUI/RecenterDialog.cpp
    GUI/RecenterDialog.hpp
    GUI/PrivacyUpdateDialog.cpp
    GUI/PrivacyUpdateDialog.hpp
    GUI/MinorsLogoutDialog.cpp
    GUI/MinorsLogoutDialog.hpp
    GUI/BonjourDialog.cpp
    GUI/BonjourDialog.hpp
    GUI/BindDialog.cpp
    GUI/BindDialog.hpp
    GUI/PartSkipCommon.hpp
    GUI/PartSkipDialog.cpp
    GUI/PartSkipDialog.hpp
    GUI/SkipPartCanvas.cpp
    GUI/SkipPartCanvas.hpp
    GUI/ModelMall.hpp
    GUI/ModelMall.cpp
    GUI/SelectMachine.hpp
    GUI/SelectMachine.cpp
    GUI/PrePrintChecker.hpp
    GUI/PrePrintChecker.cpp
    GUI/SelectMachinePop.hpp
    GUI/SelectMachinePop.cpp
    GUI/SendToPrinter.hpp
    GUI/SendToPrinter.cpp
    GUI/AmsMappingPopup.hpp
    GUI/AmsMappingPopup.cpp
    GUI/AmsMappingPopupUpdate.cpp
    GUI/MaterialItemHotend.hpp
    GUI/MaterialItemHotend.cpp
    GUI/DevSendPrintHelpers.h
    GUI/DevSendPrintHelpers.cpp
    GUI/DevMappingHelpers.h
    GUI/DevMappingHelpers.cpp
    GUI/ReleaseNote.hpp
    GUI/ReleaseNote.cpp
    GUI/VersionPolicyDialog.hpp
    GUI/VersionPolicyDialog.cpp
    GUI/HelioReleaseNote.hpp
    GUI/HelioReleaseNote.cpp
    GUI/HelioHistoryDialog.hpp
    GUI/HelioHistoryDialog.cpp
    GUI/BetaVersionDialog.hpp
    GUI/BetaVersionDialog.cpp
    GUI/SingleChoiceDialog.hpp
    GUI/SingleChoiceDialog.cpp
    GUI/CaliHistoryDialog.hpp
    GUI/CaliHistoryDialog.cpp
    GUI/CalibrationPanel.hpp
    GUI/CalibrationPanel.cpp
    GUI/CalibrationWizard.hpp
    GUI/CalibrationWizard.cpp
    GUI/CalibrationWizardPage.cpp
    GUI/CalibrationWizardPage.hpp
    GUI/CalibrationWizardStartPage.cpp
    GUI/CalibrationWizardStartPage.hpp
    GUI/CalibrationWizardPresetPage.cpp
    GUI/CalibrationWizardPresetPage.hpp
    GUI/CalibrationWizardCaliPage.cpp
    GUI/CalibrationWizardCaliPage.hpp
    GUI/CalibrationWizardSavePage.cpp
    GUI/CalibrationWizardSavePage.hpp
    GUI/calib_dlg.cpp
    GUI/calib_dlg.hpp
    GUI/Calibration.hpp
    GUI/Calibration.cpp
    GUI/PrintOptionsDialog.hpp
    GUI/PrintOptionsDialog.cpp
    GUI/PurgeModeDialog.hpp
    GUI/PurgeModeDialog.cpp
    GUI/MultiNozzleTpuTipsDialog.hpp
    GUI/MultiNozzleTpuTipsDialog.cpp
    GUI/SafetyOptionsDialog.hpp
    GUI/SafetyOptionsDialog.cpp
    GUI/CreatePresetsDialog.hpp
    GUI/CreatePresetsDialog.cpp
    GUI/CreateFilamentWebDialog.hpp
    GUI/CreateFilamentWebDialog.cpp
    GUI/EditFilamentWebDialog.hpp
    GUI/EditFilamentWebDialog.cpp
    Utils/json_diff.hpp
    Utils/json_diff.cpp
    GUI/KBShortcutsDialog.hpp
    GUI/KBShortcutsDialog.cpp
    GUI/MultiMachine.hpp
    GUI/MultiMachine.cpp
    GUI/MultiMachinePage.hpp
    GUI/MultiMachinePage.cpp
    GUI/MultiMachineManagerPage.cpp
    GUI/MultiMachineManagerPage.hpp
    GUI/MultiPrintJob.cpp
    GUI/MultiPrintJob.hpp
    GUI/MultiSendMachineModel.hpp
    GUI/MultiSendMachineModel.cpp
    GUI/MultiTaskManagerPage.hpp
    GUI/MultiTaskManagerPage.cpp
    GUI/MultiTaskModel.hpp
    GUI/MultiTaskModel.cpp
    GUI/SendMultiMachinePage.hpp
    GUI/SendMultiMachinePage.cpp
    GUI/TaskManager.cpp
    GUI/TaskManager.hpp
    GUI/RenderEnums.hpp
    GUI/GCodeRenderer/AdvancedRenderer.hpp
    GUI/GCodeRenderer/AdvancedRenderer.cpp
    GUI/GCodeRenderer/BaseRenderer.hpp
    GUI/GCodeRenderer/BaseRenderer.cpp
    GUI/GCodeRenderer/LegacyRenderer.hpp
    GUI/GCodeRenderer/LegacyRenderer.cpp
    Utils/WxFontUtils.cpp
    Utils/WxFontUtils.hpp
    Utils/EmbossStyleManager.cpp
    Utils/EmbossStyleManager.hpp
    Utils/FixModelByWin10.cpp
    Utils/FixModelByWin10.hpp
    Utils/Bonjour.cpp
    Utils/Bonjour.hpp
    Utils/FileHelp.cpp
    Utils/FileHelp.hpp
    Utils/PresetUpdater.cpp
    Utils/PresetUpdater.hpp
    Utils/VersionPolicyParser.cpp
    Utils/VersionPolicyParser.hpp
    Utils/VersionPolicyFetcher.cpp
    Utils/VersionPolicyFetcher.hpp
    Utils/VersionPolicyManager.cpp
    Utils/VersionPolicyManager.hpp
    Utils/Process.cpp
    Utils/Process.hpp
    Utils/RaycastManager.cpp
    Utils/RaycastManager.hpp
    Utils/OBB.cpp
    Utils/OBB.hpp
    Utils/Profile.hpp
    Utils/UndoRedo.cpp
    Utils/UndoRedo.hpp
    Utils/HexFile.cpp
    Utils/HexFile.hpp
    Utils/TCPConsole.cpp
    Utils/TCPConsole.hpp
    Utils/minilzo_extension.hpp
    Utils/minilzo_extension.cpp
    Utils/ColorSpaceConvert.hpp
    Utils/ColorSpaceConvert.cpp
    Utils/OctoPrint.hpp
    Utils/OctoPrint.cpp
    Utils/PrintHost.hpp
    Utils/PrintHost.cpp
    Utils/NetworkAgent.cpp
    Utils/NetworkAgent.hpp
    Utils/MKS.hpp
    Utils/MKS.cpp
    Utils/CpuMemory.cpp
    Utils/CpuMemory.hpp
    Utils/Duet.cpp
    Utils/Duet.hpp
    Utils/FlashAir.cpp
    Utils/FlashAir.hpp
    Utils/AstroBox.cpp
    Utils/AstroBox.hpp
    Utils/Repetier.cpp
    Utils/Repetier.hpp
    Utils/CalibUtils.cpp
    Utils/CalibUtils.hpp
    Utils/ProfileDescription.hpp
    Utils/FontConfigHelp.cpp
    Utils/FontConfigHelp.hpp
    Utils/FontUtils.cpp
    Utils/FontUtils.hpp
    Utils/WxFontUtils.hpp
    Utils/WxFontUtils.cpp
    Utils/HelioDragon.cpp
    Utils/HelioDragon.hpp
    Utils/HelioRetryPolicy.cpp
    Utils/HelioRetryPolicy.hpp
    Utils/HelioSupportData.cpp
    Utils/HelioSupportData.hpp
    Utils/FileTransferUtils.cpp
    Utils/FileTransferUtils.hpp
    Utils/FileTransferObject.cpp
    Utils/FileTransferObject.hpp
    Utils/CertificateVerify.hpp
    Utils/CertificateVerify.cpp
    Utils/FrameBuffer.hpp
)

add_subdirectory(GUI/DeviceCore)
add_subdirectory(GUI/DeviceTab)
add_subdirectory(GUI/fila_manager)
add_subdirectory(GUI/DeviceWeb)

if (WIN32)
    list(APPEND SLIC3R_GUI_SOURCES
            GUI/dark_mode/dark_mode.hpp
            GUI/dark_mode/IatHook.hpp
            GUI/dark_mode/UAHMenuBar.hpp
            GUI/dark_mode.hpp
            GUI/dark_mode.cpp
        )
endif ()

if (APPLE)
    list(APPEND SLIC3R_GUI_SOURCES
            Utils/RetinaHelperImpl.mm
            Utils/MacDarkMode.mm
            Utils/MacUtils.mm
            Utils/MacUtils.hpp
            GUI/RemovableDriveManagerMM.mm
            GUI/RemovableDriveManagerMM.h
            GUI/Mouse3DHandlerMac.mm
            GUI/InstanceCheckMac.mm
            GUI/InstanceCheckMac.h
            GUI/CameraFullscreenMac.mm
            GUI/CameraFullscreenMac.hpp
            GUI/TextureImportPopupDismiss.mm
            GUI/MacIME.mm
            GUI/MacIME.hpp
            GUI/wxMediaCtrl2.mm
            GUI/wxMediaCtrl2.h
            GUI/wxMediaCtrl3.h
            GUI/WindowShadowMac.mm
        )
    FIND_LIBRARY(DISKARBITRATION_LIBRARY DiskArbitration)
else ()
    list(APPEND SLIC3R_GUI_SOURCES
            GUI/AVVideoDecoder.cpp
            GUI/AVVideoDecoder.hpp
            GUI/wxMediaCtrl2.cpp
            GUI/wxMediaCtrl2.h
            GUI/wxMediaCtrl3.cpp
            GUI/wxMediaCtrl3.h
        )
endif ()

if (UNIX AND NOT APPLE)
    list(APPEND SLIC3R_GUI_SOURCES
        GUI/Printer/gstbambusrc.c
    )
endif ()

# Keep the official platform-specific source lists above intact. Add the
# reintroduced native feature components as a separate source group.
list(APPEND SLIC3R_GUI_SOURCES
    GUI/Widgets/LabeledCheckBox.cpp
    GUI/Widgets/LabeledCheckBox.hpp
    GUI/Widgets/LabeledRadioButton.cpp
    GUI/Widgets/LabeledRadioButton.hpp
    GUI/Widgets/TextArea.cpp
    GUI/Widgets/TextArea.hpp
    GUI/Widgets/ListBox.cpp
    GUI/Widgets/ListBox.hpp
    GUI/Widgets/MD3MenuModel.hpp
    GUI/Widgets/MD3MenuLive.hpp
    GUI/Widgets/MD3Menu.cpp
    GUI/Widgets/MD3Menu.hpp
    GUI/Appearance/ElementStyle.cpp
    GUI/Appearance/ThemeFollow.cpp
    GUI/Appearance/ThemeFollow.hpp
    GUI/Appearance/ThemeFollowWatcher.cpp
    GUI/Appearance/ThemeFollowWatcher.hpp
    GUI/Appearance/ElementStyle.hpp
    GUI/Appearance/ElementMotion.cpp
    GUI/Appearance/ElementMotion.hpp
    GUI/Appearance/AppearanceMotionPage.cpp
    GUI/Appearance/AppearanceMotionPage.hpp
    GUI/Appearance/AppearanceEditorPopover.cpp
    GUI/Appearance/AppearanceEditorPopover.hpp
    GUI/Presets/BlankEditorPresets.cpp
    GUI/Presets/BlankEditorPresets.hpp
    GUI/Presets/StartFromPicker.cpp
    GUI/Presets/StartFromPicker.hpp
    GUI/AppLogo/LogoPanel.cpp
    GUI/AppLogo/LogoPanel.hpp
    GUI/AppLogo/LogoRender.cpp
    GUI/AppLogo/LogoRender.hpp
    GUI/Widgets/MaterialIcon.cpp
    GUI/Widgets/MaterialIcon.hpp
    GUI/Widgets/MD3Dialog.cpp
    GUI/Widgets/MD3Dialog.hpp
    GUI/Widgets/CameraHUD.cpp
    GUI/Widgets/CameraHUD.hpp
    GUI/Widgets/DeviceLiveStrip.cpp
    GUI/Widgets/DeviceLiveStrip.hpp
    GUI/DeviceLiveReadings.hpp
    GUI/Widgets/BoundedRegex.cpp
    GUI/Widgets/BoundedRegex.hpp
    GUI/Widgets/BoundedRegexProtocol.hpp
    GUI/Widgets/RegexAnalysis.hpp
    GUI/Widgets/RegexBuilderBridgeState.hpp
    GUI/Widgets/SearchField.cpp
    GUI/Widgets/SearchField.hpp
    GUI/Widgets/CollapsibleFilterBar.cpp
    GUI/Widgets/CollapsibleFilterBar.hpp
    GUI/Widgets/CollapsibleFilterState.hpp
    GUI/Widgets/CanvasDisclosures.cpp
    GUI/Widgets/CanvasDisclosures.hpp
    GUI/Widgets/TabStripModel.hpp
    GUI/Widgets/TabStrip.cpp
    GUI/Widgets/TabStrip.hpp
    GUI/Widgets/TabStripDialogs.cpp
    GUI/Widgets/TabStripDialogs.hpp
    GUI/Widgets/SlideToConfirm.cpp
    GUI/Widgets/SlideToConfirm.hpp
    GUI/Widgets/SuperConfirmGate.cpp
    GUI/Widgets/SuperConfirmGate.hpp
    GUI/Widgets/SuperConfirmState.hpp
    GUI/Widgets/MD3ColorPicker.cpp
    GUI/Widgets/MD3ColorPicker.hpp
    GUI/Widgets/MD3Motion.cpp
    GUI/Widgets/MD3MotionPreference.cpp
    GUI/Widgets/MD3Motion.hpp
    GUI/Widgets/MD3EasingMath.hpp
    GUI/Widgets/MD3DialogChrome.cpp
    GUI/Widgets/MD3DialogChrome.hpp
    GUI/Widgets/MD3DataView.cpp
    GUI/Widgets/MD3DataView.hpp
    GUI/Widgets/MD3Grid.cpp
    GUI/Widgets/MD3Grid.hpp
    GUI/Widgets/MD3HtmlWindow.cpp
    GUI/Widgets/MD3HtmlWindow.hpp
    GUI/Widgets/MD3ScrollBars.cpp
    GUI/Widgets/MD3ScrollBars.hpp
    GUI/Widgets/MD3ScrolledWindow.cpp
    GUI/Widgets/MD3ScrolledWindow.hpp
    GUI/Widgets/RegexBuilderPopup.cpp
    GUI/Widgets/RegexBuilderPopup.hpp
    GUI/Widgets/Slider.cpp
    GUI/Widgets/Slider.hpp
    GUI/BulkFilamentDialog.cpp
    GUI/BulkFilamentDialog.hpp
    GUI/WorkspacePanel.cpp
    GUI/WorkspacePanel.hpp
    GUI/Gizmos/GLIconGlyphBridge.cpp
    GUI/Gizmos/GLIconGlyphBridge.hpp
    GUI/ModelCreator/SceneSpec.cpp
    GUI/ModelCreator/SceneSpec.hpp
    GUI/ModelCreator/ModelCreatorBackend.cpp
    GUI/ModelCreator/ModelCreatorBackend.hpp
    GUI/ModelCreator/ProcessRunner.cpp
    GUI/ModelCreator/ProcessRunner.hpp
    GUI/ModelCreator/ModelCreatorDialog.cpp
    GUI/ModelCreator/ModelCreatorDialog.hpp
    GUI/LayoutProbe.cpp
    GUI/PreferencesGeometryProbe.cpp
    GUI/PreferencesGeometryProbe.hpp
    GUI/LayoutProbe.hpp
    GUI/LanguageMode.cpp
    GUI/PersonalVocabulary.cpp
    GUI/PersonalVocabulary.hpp
    GUI/PersonalVocabularySchema.cpp
    GUI/PersonalVocabularySchema.hpp
    GUI/VocabularyDrop.cpp
    GUI/ActionSounds.cpp
    GUI/ActionSounds.hpp
    GUI/VocabularyDrop.hpp
    GUI/LanguageMode.hpp
    GUI/BilingualRegistry.cpp
    GUI/BilingualRegistry.hpp
    GUI/BilingualDecorator.cpp
    GUI/BilingualDecorator.hpp
    GUI/AppDisplayName.cpp
    GUI/AppDisplayName.hpp
    GUI/ProjectHistoryDialog.cpp
    GUI/ProjectHistoryDialog.hpp
    GUI/ChangelogDialog.cpp
    GUI/ChangelogDialog.hpp
    GUI/ConfigProfileArchive.cpp
    GUI/ConfigProfileArchive.hpp
    GUI/ConfigProfilesDialog.cpp
    GUI/ConfigProfilesDialog.hpp
    GUI/DocsBrowserDialog.cpp
    GUI/DocsBrowserDialog.hpp
    GUI/CommandPalette.cpp
    GUI/CommandPalette.hpp
    GUI/CommandPaletteIndex.cpp
    GUI/CommandPaletteIndex.hpp
    GUI/FeatureFinder/FeatureCatalogue.cpp
    GUI/FeatureFinder/FeatureCatalogue.hpp
    GUI/FeatureFinder/LocalToolsActivity.cpp
    GUI/FeatureFinder/LocalToolsActivity.hpp
    GUI/FeatureFinder/LocalToolsHub.cpp
    GUI/FeatureFinder/LocalToolsHub.hpp
    GUI/FeatureFinder/LocalToolsHubPanel.cpp
    GUI/FeatureFinder/LocalToolsHubPanel.hpp
    GUI/FeatureFinder/FeatureCommands.cpp
    GUI/FeatureFinder/FeatureCommands.hpp
    GUI/FeatureFinder/FeatureFinderPanel.cpp
    GUI/FeatureFinder/FeatureFinderPanel.hpp
    GUI/MultiSlice/MultiSliceDialog.cpp
    GUI/MultiSlice/MultiSliceDialog.hpp
    GUI/MultiSlice/MultiSliceNames.cpp
    GUI/MultiSlice/MultiSliceNames.hpp
    GUI/PreferencesRemake/PreferenceFormats.cpp
    GUI/PreferencesRemake/PreferenceFormats.hpp
    GUI/PreferencesRemake/PreferenceHistory.cpp
    GUI/PreferencesRemake/PreferenceHistory.hpp
    GUI/PreferencesRemake/PreferencePlans.cpp
    GUI/PreferencesRemake/PreferencePlans.hpp
    GUI/Export/ExportFormats.hpp
    GUI/Export/ExportEverything.cpp
    GUI/Export/ExportEverything.hpp
    GUI/Export/ExportDatasets.cpp
    GUI/Export/ExportDatasets.hpp
    GUI/Export/ExportDialog.cpp
    GUI/Export/ExportDialog.hpp
    GUI/StopPrintGate.cpp
    GUI/StopPrintGate.hpp
    GUI/PrinterHistory.cpp
    GUI/PrinterHistory.hpp
    GUI/HistorySearchStore.cpp
    GUI/HistorySearchStore.hpp
    GUI/LocalConfigHistory.cpp
    GUI/LocalConfigHistory.hpp
    GUI/PreferencesHistory.cpp
    GUI/PreferencesHistory.hpp
    GUI/PrinterWatch.cpp
    GUI/PrinterWatch.hpp
    GUI/LanModelDrop/LanModelDropModel.cpp
    GUI/LanModelDrop/LanModelDropModel.hpp
    GUI/LanModelDrop/LanModelDropFiles.cpp
    GUI/LanModelDrop/LanModelDropFiles.hpp
    GUI/LanModelDrop/LanModelDropStation.cpp
    GUI/LanModelDrop/LanModelDropStation.hpp
    GUI/LanModelDrop/LanModelDropUi.cpp
    GUI/LanModelDrop/LanModelDropUi.hpp
    GUI/LanModelDrop/LocalHost.cpp
    GUI/LanModelDrop/LocalHost.hpp
    GUI/StatusApi/StatusApiCore.hpp
    GUI/StatusApi/StatusApiServer.cpp
    GUI/StatusApi/StatusApiServer.hpp
    GUI/StatusApi/StatusApiUi.cpp
    GUI/StatusApi/StatusApiUi.hpp
    GUI/DimSumSurprise.cpp
    GUI/DimSumSurprise.hpp
    GUI/DimSumSurpriseModel.hpp
    GUI/FilamentScanner.cpp
    GUI/FilamentScanner.hpp
    GUI/TtsNarrator.cpp
    GUI/TtsNarrator.hpp
    GUI/Narration/OneCoreVoices.cpp
    GUI/Narration/OneCoreVoices.hpp
    GUI/Narration/NarrationEvents.hpp
    GUI/Narration/NarrationTransitions.hpp
    GUI/Narration/NarrationPolicy.hpp
    GUI/Narration/VoiceCatalog.hpp
    GUI/OllamaSuite/OllamaSuiteDialog.cpp
    GUI/OllamaSuite/OllamaClient.cpp
    GUI/OllamaSuite/OllamaSuiteText.cpp
    GUI/OllamaSuite/NativeLaunchAdapter.cpp
    GUI/LocalConverter/LocalConverterPanel.cpp
    GUI/FeatureServices/SurfaceRegistry.cpp
    GUI/FeatureServices/LocalSecurityServices.cpp
    GUI/FeatureServices/LocalSecurityServices.hpp
    GUI/LocalCapabilities/NativeCapabilityRegistry.cpp
    GUI/LocalCapabilities/NativeCapabilityRegistry.hpp
    GUI/LocalCapabilities/NativeCapabilityDispatch.hpp
    GUI/Documentation/OfflineDocumentation.cpp
    GUI/FeatureServices/ScheduledPreferences.cpp
    GUI/ScheduledSettings/Panel.cpp
    ../libslic3r/ScheduledSettings/Schedule.cpp
    ../libslic3r/ScheduledSettings/Service.cpp
    ../libslic3r/ScheduledSettings/Native.cpp
    ../libslic3r/StatusHub/StatusHubService.cpp
    GUI/StatusHub/StatusHubPanel.cpp
    ../libslic3r/OllamaSuite/OllamaCore.cpp
    ../libslic3r/OllamaSuite/LaunchProfiles.cpp
    ../libslic3r/OllamaSuite/PullBatch.cpp
    GUI/HomeAssistant.cpp
    GUI/HomeAssistant.hpp
    GUI/HomeAssistantTaskExecutor.hpp
    GUI/HomeAssistantTransportPolicy.cpp
    GUI/HomeAssistantTransportPolicy.hpp
    GUI/HomeAssistantSharingService.cpp
    GUI/HomeAssistantSharingService.hpp
    GUI/Schedule/ScheduledSettings.cpp
    GUI/Schedule/ScheduledSettings.hpp
    GUI/Schedule/ScheduledSettingsModel.hpp
    GUI/Schedule/ScheduledSettingsPanel.cpp
    GUI/Schedule/ScheduledSettingsPanel.hpp
    GUI/Schedule/ScheduleRulePresets.cpp
    GUI/Schedule/ScheduleRulePresets.hpp
    GUI/Schedule/ScheduleRuleStart.cpp
    GUI/Schedule/ScheduleRuleStart.hpp
    GUI/SmartHomeDialog.cpp
    GUI/SmartHomeDialog.hpp
    GUI/Base64Toolkit/Base64Codec.cpp
    GUI/Base64Toolkit/Base64Codec.hpp
    GUI/Base64Toolkit/Base64Files.cpp
    GUI/Base64Toolkit/Base64Files.hpp
    GUI/Base64Toolkit/Base64ToolkitPanel.cpp
    GUI/Base64Toolkit/Base64ToolkitPanel.hpp
    GUI/Base64Toolkit/Base64Workbench.cpp
    GUI/Base64Toolkit/Base64Workbench.hpp
    GUI/Extensions/ExtensionContext.cpp
    GUI/Extensions/ExtensionContext.hpp
    GUI/Extensions/ExtensionCore.cpp
    GUI/Extensions/ExtensionCore.hpp
    GUI/Extensions/ExtensionHost.cpp
    GUI/Extensions/ExtensionHost.hpp
    GUI/Extensions/ExtensionProcess.cpp
    GUI/Extensions/ExtensionProcess.hpp
    GUI/Extensions/ExtensionRuntime.cpp
    GUI/Extensions/ExtensionRuntime.hpp
    GUI/Extensions/BeforeSendCheck.cpp
    GUI/Extensions/BeforeSendCheck.hpp
    GUI/Extensions/ExtensionsPanel.cpp
    GUI/Extensions/ExtensionsPanel.hpp
    GUI/AttentionModes/AttentionModel.cpp
    GUI/AttentionModes/AttentionModel.hpp
    GUI/AttentionModes/AttentionService.cpp
    GUI/AttentionModes/AttentionService.hpp
    GUI/Drawing/DrawingModel.cpp
    GUI/Drawing/DrawingModel.hpp
    GUI/Drawing/DrawingPanel.cpp
    GUI/Drawing/DrawingPanel.hpp
    GUI/VirtualDisks/DiskImage.cpp
    GUI/VirtualDisks/DiskImage.hpp
    GUI/VirtualDisks/DiskPlan.cpp
    GUI/VirtualDisks/DiskPlan.hpp
    GUI/VirtualDisks/DiskSystem.cpp
    GUI/VirtualDisks/DiskSystem.hpp
    GUI/VirtualDisks/VirtualDisksPanel.cpp
    GUI/VirtualDisks/VirtualDisksPanel.hpp
    GUI/VirtualMachines/VmPlan.cpp
    GUI/VirtualMachines/VmPlan.hpp
    GUI/VirtualMachines/VirtualMachinesPanel.cpp
    GUI/VirtualMachines/VirtualMachinesPanel.hpp
    GUI/InstallerBuilder/InstallerPlan.cpp
    GUI/InstallerBuilder/InstallerPlan.hpp
    GUI/InstallerBuilder/InstallerBuilderPanel.cpp
    GUI/InstallerBuilder/InstallerBuilderPanel.hpp
    GUI/WebAppBuilder/WebAppPlan.cpp
    GUI/WebAppBuilder/WebAppPlan.hpp
    GUI/WebAppBuilder/WebAppBuilderPanel.cpp
    GUI/WebAppBuilder/WebAppBuilderPanel.hpp
    GUI/GlassWeb/GlassBridge.cpp
    GUI/GlassWeb/GlassBridge.hpp
    GUI/GlassWeb/GlassWebPanel.cpp
    GUI/GlassWeb/GlassWebPanel.hpp
    GUI/NetworkPlugin/PluginAutoInstall.cpp
    GUI/NetworkPlugin/PluginAutoInstall.hpp
    GUI/NetworkPlugin/NetworkPluginInstaller.cpp
    GUI/NetworkPlugin/NetworkPluginInstaller.hpp
    GUI/RemoteQuickPack/RemotePackPlan.cpp
    GUI/RemoteQuickPack/RemotePackPlan.hpp
    GUI/RemoteQuickPack/RemotePackCrypto.cpp
    GUI/RemoteQuickPack/RemotePackCrypto.hpp
    GUI/RemoteQuickPack/RemoteQuickPackPanel.cpp
    GUI/RemoteQuickPack/RemoteQuickPackPanel.hpp
    GUI/GameServers/ServerModel.cpp
    GUI/GameServers/ServerModel.hpp
    GUI/GameServers/ServerSystem.cpp
    GUI/GameServers/ServerSystem.hpp
    GUI/GameServers/ContentCatalogDialog.cpp
    GUI/GameServers/WorldJarData.cpp
    GUI/GameServers/WorldRecoveryDialog.cpp
    GUI/GameServers/VersionReport.cpp
    GUI/GameServers/ServerArchive.cpp
    GUI/GameServers/LocalBedrockRecovery.cpp
    GUI/GameServers/LocalJavaInstall.cpp
    GUI/GameServers/RconCredential.cpp
    GUI/GameServers/BedrockDownloadsDialog.cpp
    GUI/GameServers/TargetContentDialog.cpp
    GUI/GameServers/ManagedSchedules.cpp
    GUI/GameServers/TargetSettings.cpp
    GUI/GameServers/BedrockSettings.cpp
    GUI/GameServers/BedrockSettingsDialog.cpp
    GUI/GameServers/BedrockContent.cpp
    GUI/GameServers/BedrockLifecycle.cpp
    GUI/GameServers/ContentLifecycle.cpp
    GUI/GameServers/ContentLifecycleDialog.cpp
    GUI/GameServers/ContentInstaller.cpp
    GUI/GameServers/NativeServersDialog.cpp
    GUI/GameServers/ContainerServersDialog.cpp
    GUI/GameServers/ServersPanel.cpp
    GUI/GameServers/ServersPanel.hpp
    GUI/ElementLocks/LockModel.cpp
    GUI/ElementLocks/LockModel.hpp
    GUI/ElementLocks/LockService.cpp
    GUI/ElementLocks/LockService.hpp
    GUI/LiveCharts/LiveChartsPanel.cpp
    GUI/LiveCharts/LiveChartsPanel.hpp
    GUI/LiveCharts/LiveSeries.cpp
    GUI/LiveCharts/LiveSeries.hpp
    GUI/ViewTools/ObjectViews.cpp
    GUI/ViewTools/ObjectViews.hpp
    GUI/ViewTools/SnapGrid.cpp
    GUI/ViewTools/SnapGrid.hpp
    GUI/SetupWizard/SetupModel.cpp
    GUI/SetupWizard/SetupModel.hpp
    GUI/SetupWizard/SetupWizardDialog.cpp
    GUI/SetupWizard/SetupWizardDialog.hpp
    GUI/PrinterFaultReference.cpp
    GUI/PrinterFaultReference.hpp
    GUI/Melody/MelodyModel.hpp
    GUI/Melody/MelodyCreatorDialog.cpp
    GUI/Melody/MelodyCreatorDialog.hpp
    GUI/DoorChime/DoorChime.hpp
    GUI/DoorChime/DoorChimeService.cpp
    GUI/DoorChime/DoorChimeService.hpp
    GUI/DoorChime/DoorChimeCard.cpp
    GUI/DoorChime/DoorChimeCard.hpp
    GUI/DoorChime/DoorMonitorSetup.cpp
    GUI/DoorChime/DoorMonitorSetup.hpp
    GUI/DoorChime/DoorMonitorQueue.cpp
    GUI/DoorChime/DoorMonitorQueue.hpp
    GUI/PrintCooldown/PrintCooldown.hpp
    GUI/PrintCooldown/PrintCooldownService.cpp
    GUI/PrintCooldown/PrintCooldownService.hpp
    GUI/PrintCooldown/PrintCooldownCard.cpp
    GUI/PrintCooldown/PrintCooldownCard.hpp
    GUI/third_party/qrcodegen.cpp
    GUI/third_party/qrcodegen.hpp
    GUI/ModelPreviewDialog.hpp
    GUI/ModelPreviewDialog.cpp
    GUI/ProjectTabBar.cpp
    GUI/ProjectTabBar.hpp
    GUI/NotificationHistory.cpp
    GUI/NotificationHistory.hpp
    GUI/NotificationCenterPanel.cpp
    GUI/NotificationCenterPanel.hpp
    Utils/ExternalEditor.cpp
    Utils/ExternalEditor.hpp
)

if (WIN32)
    list(APPEND SLIC3R_GUI_SOURCES
        GUI/WindowsNativeVisualSmoke.cpp
        GUI/WindowsNativeVisualSmoke.hpp
    )
endif ()

# MSVC+Ninja embeds debug info in every object (/Z7, see top-level CMakeLists),
# which pushes a static libslic3r_gui.lib past the 4 GB .lib format limit
# (LNK1248). An OBJECT library hands the objects straight to the linker and
# never produces that archive.
if (MSVC AND SLIC3R_MSVC_PDB AND CMAKE_GENERATOR MATCHES "Ninja")
    add_library(libslic3r_gui OBJECT ${SLIC3R_GUI_SOURCES})
else ()
    add_library(libslic3r_gui STATIC ${SLIC3R_GUI_SOURCES})
endif ()

if (TARGET device_page_build)
    add_dependencies(libslic3r_gui device_page_build)
endif()

# Build the offline documentation from the current articles, not an old snapshot.
file(GLOB_RECURSE SLIC3R_DOCS_INPUTS CONFIGURE_DEPENDS
    "${TOP_LEVEL_PROJECT_DIR}/docs/features/*"
    "${TOP_LEVEL_PROJECT_DIR}/docs/screenshots/*")
set(SLIC3R_DOCS_BUNDLE "${SLIC3R_RESOURCES_DIR}/docs/bundle.json")
add_custom_command(
    OUTPUT "${SLIC3R_DOCS_BUNDLE}" "${SLIC3R_DOCS_BUNDLE}.stamp"
    COMMAND ${CMAKE_COMMAND}
        "-DDOCS_SOURCE=${TOP_LEVEL_PROJECT_DIR}/docs"
        "-DDOCS_OUTPUT=${SLIC3R_RESOURCES_DIR}/docs"
        -P "${TOP_LEVEL_PROJECT_DIR}/cmake/modules/BundleDocs.cmake"
    COMMAND ${CMAKE_COMMAND} -E touch "${SLIC3R_DOCS_BUNDLE}.stamp"
    DEPENDS ${SLIC3R_DOCS_INPUTS} "${TOP_LEVEL_PROJECT_DIR}/cmake/modules/BundleDocs.cmake"
    COMMENT "Bundling offline feature documentation"
    VERBATIM
)
add_custom_target(docs_bundle DEPENDS "${SLIC3R_DOCS_BUNDLE}" "${SLIC3R_DOCS_BUNDLE}.stamp")
set_property(TARGET docs_bundle PROPERTY FOLDER "resources")
add_dependencies(libslic3r_gui docs_bundle)
if (TARGET device_page_html_build)
    add_dependencies(libslic3r_gui device_page_html_build)
endif()

#if (MSVC)
#    target_compile_options(libslic3r_gui PRIVATE /Od /Zi)
#else ()
#    target_compile_options(libslic3r_gui PRIVATE -O0 -g)
#endif ()

target_include_directories(libslic3r_gui PRIVATE Utils)
target_include_directories(libslic3r_gui PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../)

if (WIN32)
    target_include_directories(libslic3r_gui PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../../deps/WebView2/include)
endif()

# The GUI library also compiles shared ../libslic3r service sources, which
# a tree grouping rooted here rejects at configure time on every generator.
include(SourceGroupTree)
bambu_source_group_tree(ROOT ${CMAKE_CURRENT_SOURCE_DIR}
    OUTSIDE_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..
    OUTSIDE_PREFIX "Shared"
    FILES ${SLIC3R_GUI_SOURCES})

encoding_check(libslic3r_gui)

# libharu: hpdf.lib on Windows (separate Debug build under lib/Debug), libhpdf.a
# on Linux/macOS. Use find_library so every CMAKE_PREFIX_PATH entry is searched
# and the platform-specific library name is resolved automatically, instead of
# hardcoding ${CMAKE_PREFIX_PATH}/lib (which breaks when it is a multi-path list).
if (WIN32)
    find_library(HPDF_LIBRARY_RELEASE NAMES hpdf)
    find_library(HPDF_LIBRARY_DEBUG NAMES hpdf PATH_SUFFIXES Debug)
    set(HPDF_LIBRARY
        $<$<CONFIG:Debug>:${HPDF_LIBRARY_DEBUG}>
        $<$<NOT:$<CONFIG:Debug>>:${HPDF_LIBRARY_RELEASE}>)
else ()
    find_library(HPDF_LIBRARY NAMES hpdf hpdfd HINTS lib REQUIRED)
endif ()

target_link_libraries(libslic3r_gui libslic3r cereal imgui imguizmo minilzo GLEW::GLEW OpenGL::GL hidapi
    ${HPDF_LIBRARY}
    ${wxWidgets_LIBRARIES} glfw libcurl OpenSSL::SSL OpenSSL::Crypto)
target_link_libraries(libslic3r_gui libslic3r_workspace)
if(NOT TARGET status_hub_client)
    set(STATUS_HUB_CLIENT_BUILD_EXAMPLE OFF CACHE BOOL "Build Status Hub client example" FORCE)
    add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../../libs/status-hub-client/cpp" "${CMAKE_CURRENT_BINARY_DIR}/status_hub_client")
endif()
target_link_libraries(libslic3r_gui status_hub_client)
if(NOT TARGET libslic3r_local_security)
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../libslic3r/LocalSecurity ${CMAKE_CURRENT_BINARY_DIR}/local_security)
endif()
target_link_libraries(libslic3r_gui libslic3r_local_security)
# Local security panels extend libslic3r_gui and need the security libraries
# declared above, so include them only after both exist.
include(${CMAKE_CURRENT_SOURCE_DIR}/GUI/LocalSecurity/CMakeLists.txt)

# Compile the converter broker and contained worker from one implementation.
# Headers come only from an explicitly supplied, verified SDK, never PATH.
# The root Windows build entry points and the hosted release workflow stage
# that SDK with scripts/windows/Install-LocalPdfTools.ps1 and pass it on each
# configure; any other configure must pass it explicitly.
set(LOCAL_CONVERTER_QPDF_SDK "" CACHE PATH "Verified qpdf 12.4.2 SDK root")
string(CONCAT _local_converter_qpdf_sdk_help
    "build.bat, build-installer.bat, OneClickBuildInstaller.cmd, build_win.bat and the hosted "
    "Windows build workflow stage it automatically (PowerShell 7 is required). For a manual "
    "configure, run "
    "'pwsh -NoProfile -File scripts/windows/Install-LocalPdfTools.ps1 "
    "-Destination artifacts/local-pdf/runtime -SdkDestination artifacts/local-pdf/sdk' "
    "from the repository root, then pass "
    "-DLOCAL_CONVERTER_QPDF_SDK=${CMAKE_SOURCE_DIR}/artifacts/local-pdf/sdk")
add_library(libslic3r_local_converter STATIC
    ../libslic3r/LocalConverter/Converter.cpp
    ../libslic3r/LocalConverter/ArchiveAdapter.cpp
    ../libslic3r/LocalConverter/Worker.cpp)
target_compile_features(libslic3r_local_converter PUBLIC cxx_std_17)
target_include_directories(libslic3r_local_converter PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/..")
target_link_libraries(libslic3r_local_converter PUBLIC miniz)
if(LOCAL_CONVERTER_QPDF_SDK)
    if(NOT EXISTS "${LOCAL_CONVERTER_QPDF_SDK}/include/qpdf/qpdf-c.h")
        message(FATAL_ERROR "LOCAL_CONVERTER_QPDF_SDK (${LOCAL_CONVERTER_QPDF_SDK}) does not contain the verified qpdf C API header include/qpdf/qpdf-c.h. ${_local_converter_qpdf_sdk_help}")
    endif()
    target_sources(libslic3r_local_converter PRIVATE
        ../libslic3r/LocalConverter/PdfAdapter.cpp
        ../libslic3r/LocalConverter/PdfRequest.cpp
        ../libslic3r/LocalConverter/PdfPackage.cpp)
    target_include_directories(libslic3r_local_converter PRIVATE "${LOCAL_CONVERTER_QPDF_SDK}/include")
    target_compile_definitions(libslic3r_local_converter PUBLIC LOCAL_CONVERTER_WITH_PDF=1)
else()
    message(FATAL_ERROR "The native converter requires LOCAL_CONVERTER_QPDF_SDK from the verified qpdf bundle. ${_local_converter_qpdf_sdk_help}")
endif()
if(WIN32)
    target_link_libraries(libslic3r_local_converter PUBLIC bcrypt userenv advapi32)
endif()
add_executable(BambuStudio_converter_worker ../libslic3r/LocalConverter/WorkerMain.cpp)
target_link_libraries(BambuStudio_converter_worker PRIVATE libslic3r_local_converter)
add_custom_command(TARGET BambuStudio_converter_worker POST_BUILD
    COMMAND ${CMAKE_COMMAND}
        "-DWORKER=$<TARGET_FILE:BambuStudio_converter_worker>"
        "-DRECEIPT=$<TARGET_FILE_DIR:BambuStudio_converter_worker>/converter-worker.sha256"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/GUI/FeatureServices/WriteConverterReceipt.cmake"
    VERBATIM)
if(WIN32)
    install(TARGETS BambuStudio_converter_worker RUNTIME DESTINATION "${CMAKE_INSTALL_PREFIX}")
    install(FILES "$<TARGET_FILE_DIR:BambuStudio_converter_worker>/converter-worker.sha256"
        DESTINATION "${CMAKE_INSTALL_PREFIX}")
endif()
target_link_libraries(libslic3r_gui libslic3r_local_converter)
#target_link_libraries(libslic3r_gui libslic3r cereal imgui imguizmo minilzo GLEW::GLEW OpenGL::GL hidapi libcurl OpenSSL::SSL OpenSSL::Crypto ${wxWidgets_LIBRARIES} glfw)

if (MSVC)
    target_link_libraries(libslic3r_gui Setupapi.lib dwmapi.lib Advapi32.lib ole32.lib oleaut32.lib
        bcrypt.lib wintrust.lib shell32.lib uuid.lib ws2_32.lib winhttp.lib iphlpapi.lib user32.lib version.lib Crypt32.lib)
elseif (CMAKE_SYSTEM_NAME STREQUAL "Linux")
    FIND_LIBRARY(WAYLAND_SERVER_LIBRARIES NAMES wayland-server)
    FIND_LIBRARY(WAYLAND_EGL_LIBRARIES    NAMES wayland-egl)
    FIND_LIBRARY(WAYLAND_CLIENT_LIBRARIES NAMES wayland-client)
    find_package(CURL REQUIRED)
    target_link_libraries(libslic3r_gui ${DBUS_LIBRARIES} OSMesa)
    target_link_libraries(libslic3r_gui
        OpenGL::EGL
        ${WAYLAND_SERVER_LIBRARIES}
        ${WAYLAND_EGL_LIBRARIES}
        ${WAYLAND_CLIENT_LIBRARIES}
        ${CURL_LIBRARIES}
    )
elseif (APPLE)
    target_link_libraries(libslic3r_gui ${DISKARBITRATION_LIBRARY})
endif()

if (SLIC3R_STATIC)
    # FIXME: This was previously exported by wx-config but the wxWidgets
    # cmake build forgets this and the build fails in debug mode (or on raspberry release)
    target_compile_definitions(libslic3r_gui PUBLIC -DwxDEBUG_LEVEL=0)
endif()

if (SLIC3R_STATIC AND NOT SLIC3R_STATIC_EXCLUDE_CURL AND UNIX AND NOT APPLE)
    target_compile_definitions(libslic3r_gui PRIVATE OPENSSL_CERT_OVERRIDE)
endif ()

if (SLIC3R_PCH AND NOT SLIC3R_SYNTAXONLY)
    add_precompiled_header(libslic3r_gui pchheader.hpp FORCEINCLUDE)
endif ()

# Only Utils/FixModelByWin10.cpp uses the Windows 10 SDK. Keep HAS_WIN10SDK and the SDK
# include path off the target, so a change of the SDK result rebuilds one file, not all.
# WIN10SDK_PATH (CMake or environment variable) points to an SDK include directory and has
# priority. Otherwise the SDK is found through the registry, so the result does not depend
# on the shell that runs CMake. The vcvars variables (WindowsSdkDir, WindowsSDKVersion) are
# the last fallback, for SDKs without a registry entry. The result is cached: remove
# WIN10SDK_INCLUDE_PATH from the cache to search again.
if (WIN32)
    if (NOT DEFINED WIN10SDK_PATH AND DEFINED ENV{WIN10SDK_PATH})
        set(WIN10SDK_PATH "$ENV{WIN10SDK_PATH}")
    endif ()
    get_filename_component(_win10sdk_root
        "[HKEY_LOCAL_MACHINE\\SOFTWARE\\Microsoft\\Windows Kits\\Installed Roots;KitsRoot10]" ABSOLUTE)
    file(GLOB _win10sdk_versions LIST_DIRECTORIES true "${_win10sdk_root}/Include/10.*")
    list(SORT _win10sdk_versions)
    list(REVERSE _win10sdk_versions) # newest SDK first
    if (DEFINED ENV{WindowsSdkDir})
        list(APPEND _win10sdk_versions "$ENV{WindowsSdkDir}/Include/$ENV{WindowsSDKVersion}")
    endif ()
    find_path(WIN10SDK_INCLUDE_PATH winrt/windows.graphics.printing3d.h
        HINTS ${WIN10SDK_PATH}
        PATHS ${_win10sdk_versions}
        NO_DEFAULT_PATH)
    if (WIN10SDK_INCLUDE_PATH)
        message("Building with Win10 Netfabb STL fixing service support")
        set_source_files_properties(Utils/FixModelByWin10.cpp PROPERTIES
            COMPILE_DEFINITIONS HAS_WIN10SDK
            INCLUDE_DIRECTORIES "${WIN10SDK_INCLUDE_PATH}")
    else ()
        message("winrt/windows.graphics.printing3d.h was not found in the Windows 10 SDK")
        message("Building without Win10 Netfabb STL fixing service support")
    endif ()
endif ()

if (NOT APPLE)
    pkg_check_modules(LIBAV REQUIRED IMPORTED_TARGET
        libavcodec
        libswscale
        libavutil
    )
    target_link_libraries(libslic3r_gui PkgConfig::LIBAV)
endif()

# We need to implement some hacks for wxWidgets and touch the underlying GTK
# layer and sub-libraries. This forces us to use the include locations and
# link these libraries.
if (UNIX AND NOT APPLE)
    find_package(GTK${SLIC3R_GTK} REQUIRED)
    target_include_directories(libslic3r_gui PRIVATE ${GTK${SLIC3R_GTK}_INCLUDE_DIRS})
    target_link_libraries(libslic3r_gui ${GTK${SLIC3R_GTK}_LIBRARIES})

    pkg_check_modules(WEBKIT2GTK_4_1 QUIET webkit2gtk-4.1)
    if (WEBKIT2GTK_4_1_FOUND)
        target_compile_definitions(libslic3r_gui PRIVATE BBL_WEBKITGTK_4_1)
    else ()
        pkg_check_modules(WEBKIT2GTK_4_0 QUIET webkit2gtk-4.0)
        if (WEBKIT2GTK_4_0_FOUND)
            target_compile_definitions(libslic3r_gui PRIVATE BBL_WEBKITGTK_4_0)
        else ()
            message(FATAL_ERROR "Neither webkit2gtk-4.1 nor webkit2gtk-4.0 was found.")
        endif ()
    endif ()

    # We add GStreamer for bambu:/// support.
    pkg_check_modules(GSTREAMER REQUIRED gstreamer-1.0)
    pkg_check_modules(GST_BASE REQUIRED gstreamer-base-1.0)
    target_link_libraries(libslic3r_gui ${GSTREAMER_LIBRARIES} ${GST_BASE_LIBRARIES})
    target_include_directories(libslic3r_gui PRIVATE ${GSTREAMER_INCLUDE_DIRS} ${GST_BASE_INCLUDE_DIRS})
endif ()

# Add a definition so that we can tell we are compiling slic3r.
target_compile_definitions(libslic3r_gui PRIVATE SLIC3R_CURRENTLY_COMPILING_GUI_MODULE)
