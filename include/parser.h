#ifndef PARSER_H
#define PARSER_H

#include "file_loader.h"
#include "keyword_data.h"

KeywordData_Status start_parsing(FileString filestring, const char *filename);

#endif
