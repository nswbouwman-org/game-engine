#pragma once

#include <map>
#include <string>

#include "facades/IJsonFacade.h"
#include "save/SaveRecords.h"

namespace engine
{

	// Version 1 save file: an entries list of key, type and value.
	// IJsonFacade does the JSON. This only knows the save schema.
	bool ReadSaveDocument(IJsonFacade& json, std::map<std::string, SaveRecord>& values, std::string& reason);
	void WriteSaveDocument(IJsonFacade& json, const std::map<std::string, SaveRecord>& values);

} // namespace engine
