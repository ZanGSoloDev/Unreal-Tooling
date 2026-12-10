// Copyright Tristan Letourneau. All Rights Reserved.

#include "AGLSEditor.h"

#define LOCTEXT_NAMESPACE "FAGLSEditorModule"
DEFINE_LOG_CATEGORY(LogAGLSEditor);


void FAGLSEditorModule::StartupModule()
{
	UE_LOG(LogAGLSEditor, Log, TEXT("AGLSEditor module started"));
}

void FAGLSEditorModule::ShutdownModule()
{
    
}

#undef LOCTEXT_NAMESPACE
    
IMPLEMENT_MODULE(FAGLSEditorModule, AGLSEditor)