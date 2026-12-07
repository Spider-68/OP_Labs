#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <float.h>

#define FILE_SIGNATURE "hello_world"
#define SIG_LEN 20
#define NAME_LEN 64
#define MAX_FILENAME 128
#define MAX_INPUT_VAL 1e12

typedef struct {
	char* name;
	float area;
	float population;
} record;

typedef struct {
	char name[NAME_LEN];
	float area;
	float population;
} DiskRecord;

typedef struct {
	char signature[SIG_LEN];
	int count;
	int isSorted;
	int sortOrder;
	int sortField;
} FileHeader;

void clearInputBuffer() {
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
}

int readLine(char* buf, int size) {
	int len;
	if (fgets(buf, size, stdin) == NULL) exit(0);
	len = (int)strnlen_s(buf, (size_t)size);
	if (len > 0 && buf[len - 1] == '\n') {
		buf[len - 1] = '\0';
		return 1;
	}
	if (feof(stdin)) return 1;
	clearInputBuffer();
	printf("Error: Input is too long (max %d characters).\n", size - 2);
	return 0;
}

int readIntRange(const char* prompt, int lo, int hi, int* out) {
	char buf[100], * p, * end;
	long val;
	int valid = 0;
	do {
		printf("%s", prompt);
		if (!readLine(buf, sizeof(buf))) continue;
		p = buf;
		while (*p == ' ' || *p == '\t') p++;
		if (*p == '\0') {
			printf("Error: Empty input. Enter an integer from %d to %d.\n", lo, hi);
			continue;
		}
		val = strtol(p, &end, 10);
		while (*end == ' ' || *end == '\t') end++;
		if (*end != '\0' || val < lo || val > hi) {
			printf("Error: Invalid input. Enter an integer from %d to %d.\n", lo, hi);
			continue;
		}
		*out = (int)val;
		valid = 1;
	} while (!valid);
	return 1;
}

int readPositiveFloat(const char* prompt, float* out) {
	char buf[100], cleanBuf[100], * p, * end;
	double val;
	int i, valid = 0;
	do {
		printf("%s", prompt);
		if (!readLine(buf, sizeof(buf))) continue;
		i = 0;
		for (p = buf; *p != '\0'; p++) {
			char c = *p;
			if (c == ',') c = '.';
			if (!((c >= '0' && c <= '9') || c == '+' || c == '-' || c == '.' ||
				c == 'e' || c == 'E' || c == ' ' || c == '\t')) {
				i = -1;
				break;
			}
			cleanBuf[i++] = c;
		}
		if (i == -1) {
			printf("Error: Invalid character. Enter a positive number.\n");
			continue;
		}
		cleanBuf[i] = '\0';
		val = strtod(cleanBuf, &end);
		if (end == cleanBuf) {
			printf("Error: Invalid number format.\n");
			continue;
		}
		while (*end == ' ' || *end == '\t') end++;
		if (*end != '\0') {
			printf("Error: Extra characters after number.\n");
			continue;
		}
		if (isnan(val) || isinf(val) || val <= 0.0 || val > MAX_INPUT_VAL) {
			printf("Error: Value must be strictly greater than 0 and <= 1e12.\n");
			continue;
		}
		*out = (float)val;
		valid = 1;
	} while (!valid);
	return 1;
}

int readRegionName(const char* prompt, char* outName, int maxLen) {
	char buf[256], * start, * end;
	int valid = 0;
	do {
		printf("%s", prompt);
		if (!readLine(buf, sizeof(buf))) continue;
		start = buf;
		while (*start == ' ' || *start == '\t') start++;
		if (*start == '\0') {
			printf("Error: Region name cannot be empty.\n");
			continue;
		}
		end = start + strnlen_s(start, sizeof(buf)) - 1;
		while (end > start && (*end == ' ' || *end == '\t')) {
			*end = '\0';
			end--;
		}
		if ((int)strnlen_s(start, sizeof(buf)) >= maxLen) {
			printf("Error: Region name is too long (max %d characters).\n", maxLen - 1);
			continue;
		}
		strcpy_s(outName, (rsize_t)maxLen, start);
		valid = 1;
	} while (!valid);
	return 1;
}

int isValidFileName(const char* name) {
	const char* badChars = "<>:\"/\\|?*";
	int i;
	if (name[0] == '\0') return 0;
	for (i = 0; name[i] != '\0'; i++) {
		if ((unsigned char)name[i] < 32 || strchr(badChars, name[i]) != NULL) return 0;
	}
	return 1;
}

int readFileName(const char* prompt, char* fileName, int maxLen) {
	char buf[256], * start, * end;
	int valid = 0;
	do {
		printf("%s", prompt);
		if (!readLine(buf, sizeof(buf))) continue;
		start = buf;
		while (*start == ' ' || *start == '\t') start++;
		end = start + strnlen_s(start, sizeof(buf)) - 1;
		while (end >= start && (*end == ' ' || *end == '\t')) {
			*end = '\0';
			end--;
		}
		if (strcmp(start, "0") == 0) return 0;
		if ((int)strnlen_s(start, sizeof(buf)) >= maxLen || !isValidFileName(start)) {
			printf("Error: Invalid file name. Try again (or enter 0 to return to menu).\n");
			continue;
		}
		strcpy_s(fileName, (rsize_t)maxLen, start);
		valid = 1;
	} while (!valid);
	return 1;
}

int fileExists(const char* fileName) {
	FILE* f = NULL;
	if (fopen_s(&f, fileName, "rb") == 0 && f != NULL) {
		fclose(f);
		return 1;
	}
	return 0;
}

int validateFile(const char* fileName, FileHeader* outHeader) {
	FILE* f = NULL;
	FileHeader hdr;
	long fileSize, expectedSize;

	if (!fileExists(fileName)) {
		printf("Error: File '%s' does not exist.\n", fileName);
		return 0;
	}

	if (fopen_s(&f, fileName, "rb") != 0 || f == NULL) {
		printf("Error: Cannot open file '%s'.\n", fileName);
		return 0;
	}

	if (fread_s(&hdr, sizeof(FileHeader), sizeof(FileHeader), 1, f) != 1) {
		fclose(f);
		printf("Error: File signature is invalid.\n");
		return 0;
	}

	hdr.signature[SIG_LEN - 1] = '\0';
	if (strcmp(hdr.signature, FILE_SIGNATURE) != 0) {
		fclose(f);
		printf("Error: File signature is invalid. Access denied!\n");
		return 0;
	}

	fseek(f, 0, SEEK_END);
	fileSize = ftell(f);
	fclose(f);

	if (hdr.count < 0) {
		printf("Error: Corrupted file header.\n");
		return 0;
	}

	expectedSize = (long)sizeof(FileHeader) + (long)hdr.count * (long)sizeof(DiskRecord);
	if (fileSize != expectedSize) {
		printf("Error: File structure is corrupted.\n");
		return 0;
	}

	if (outHeader != NULL) *outHeader = hdr;
	return 1;
}

int ensureActiveValidFile(char* currentFile, FileHeader* hdr) {
	char tempName[MAX_FILENAME];
	int valid = 0;
	if (currentFile[0] != '\0') {
		if (validateFile(currentFile, hdr)) return 1;
		currentFile[0] = '\0';
	}
	do {
		if (!readFileName("There is no active valid file, enter file name (or 0 to cancel): ", tempName, MAX_FILENAME)) {
			return 0;
		}
		if (validateFile(tempName, hdr)) {
			strcpy_s(currentFile, MAX_FILENAME, tempName);
			valid = 1;
		}
	} while (!valid);
	return 1;
}

void inputRecord(record* rec) {
	char nameBuf[NAME_LEN];
	size_t allocSize;
	readRegionName("Enter the region: ", nameBuf, NAME_LEN);
	allocSize = strnlen_s(nameBuf, NAME_LEN) + 1;
	rec->name = (char*)malloc(allocSize);
	if (rec->name == NULL) {
		printf("Fatal error: Out of memory.\n");
		exit(1);
	}
	strcpy_s(rec->name, allocSize, nameBuf);
	readPositiveFloat("Enter the area: ", &rec->area);
	readPositiveFloat("Enter the population: ", &rec->population);
}

void freeRecord(record* rec) {
	if (rec->name != NULL) {
		free(rec->name);
		rec->name = NULL;
	}
}

DiskRecord toDiskRecord(const record* rec) {
	DiskRecord dr;
	memset(&dr, 0, sizeof(DiskRecord));
	strncpy_s(dr.name, NAME_LEN, rec->name, _TRUNCATE);
	dr.area = rec->area;
	dr.population = rec->population;
	return dr;
}

void formatCleanFloat(float value, char* buf, size_t bufSize) {
	int len;
	sprintf_s(buf, bufSize, "%.4f", value);
	len = (int)strnlen_s(buf, bufSize);
	while (len > 0 && buf[len - 1] == '0') {
		buf[--len] = '\0';
	}
	if (len > 0 && buf[len - 1] == '.') {
		buf[--len] = '\0';
	}
}

void printSingleRecord(int index1Based, const DiskRecord* dr) {
	char areaStr[64], popStr[64];
	formatCleanFloat(dr->area, areaStr, sizeof(areaStr));
	formatCleanFloat(dr->population, popStr, sizeof(popStr));
	printf("%d) Region: %s\n", index1Based, dr->name);
	printf("   Area: %s\n", areaStr);
	printf("   Population: %s\n", popStr);
}

int compareRecords(const DiskRecord* a, const DiskRecord* b, int field, int order) {
	int cmp = 0;
	if (field == 0) {
		cmp = _stricmp(a->name, b->name);
		if (cmp == 0) cmp = strcmp(a->name, b->name);
	}
	else if (field == 1) {
		if (a->area < b->area) cmp = -1;
		else if (a->area > b->area) cmp = 1;
	}
	else {
		if (a->population < b->population) cmp = -1;
		else if (a->population > b->population) cmp = 1;
	}
	return (order == 1) ? -cmp : cmp;
}

void opCreateFile(char* currentFile) {
	char fileName[MAX_FILENAME];
	FILE* f = NULL;
	FileHeader hdr;
	int created = 0;

	do {
		if (!readFileName("Enter file name (or 0 to cancel): ", fileName, MAX_FILENAME)) {
			return;
		}
		if (fileExists(fileName)) {
			printf("Error: File '%s' already exists, choose another name.\n", fileName);
			continue;
		}
		if (fopen_s(&f, fileName, "wb") != 0 || f == NULL) {
			printf("Error: Failed to create file '%s', choose another name.\n", fileName);
			continue;
		}
		created = 1;
	} while (!created);

	memset(&hdr, 0, sizeof(FileHeader));
	strcpy_s(hdr.signature, SIG_LEN, FILE_SIGNATURE);
	hdr.count = 0;
	hdr.isSorted = 0;
	hdr.sortOrder = 2;
	hdr.sortField = 0;

	if (fwrite(&hdr, sizeof(FileHeader), 1, f) != 1) {
		fclose(f);
		remove(fileName);
		printf("Error: Failed to write file header.\n");
		return;
	}

	fclose(f);
	strcpy_s(currentFile, MAX_FILENAME, fileName);
	printf("File '%s' has been successfully created.\n", currentFile);
}

void opReadAllRecords(char* currentFile) {
	FileHeader hdr;
	FILE* f = NULL;
	DiskRecord dr;
	int i;

	if (!ensureActiveValidFile(currentFile, &hdr)) return;

	if (hdr.count == 0) {
		printf("File '%s' is empty (0 records).\n", currentFile);
		return;
	}

	if (fopen_s(&f, currentFile, "rb") != 0 || f == NULL) {
		printf("Error: Cannot open file '%s'.\n", currentFile);
		return;
	}

	fseek(f, sizeof(FileHeader), SEEK_SET);
	printf("\n--- Records in '%s' (total: %d) ---\n", currentFile, hdr.count);
	for (i = 0; i < hdr.count; i++) {
		if (fread_s(&dr, sizeof(DiskRecord), sizeof(DiskRecord), 1, f) != 1) {
			printf("Error: Read error at record %d.\n", i + 1);
			break;
		}
		printSingleRecord(i + 1, &dr);
	}
	fclose(f);
}

void opDeleteFile(char* currentFile) {
	FileHeader hdr;
	char buf[100], * p;

	if (!ensureActiveValidFile(currentFile, &hdr)) return;

	printf("Are you sure you want to delete '%s'? Enter 1 to delete or anything else to cancel: ", currentFile);
	if (!readLine(buf, sizeof(buf))) return;

	p = buf;
	while (*p == ' ' || *p == '\t') p++;
	if (strcmp(p, "1") != 0) {
		printf("Deletion cancelled.\n");
		return;
	}

	if (remove(currentFile) == 0) {
		printf("File '%s' has been successfully deleted.\n", currentFile);
		currentFile[0] = '\0';
	}
	else {
		printf("Error: Could not delete file '%s' (maybe it is open in another program).\n", currentFile);
	}
}

void opCreateRecord(char* currentFile) {
	FileHeader hdr;
	record rec;
	DiskRecord newDr, curDr;
	FILE* f = NULL;
	int insertPos, i;

	if (!ensureActiveValidFile(currentFile, &hdr)) return;

	inputRecord(&rec);
	newDr = toDiskRecord(&rec);
	freeRecord(&rec);

	if (fopen_s(&f, currentFile, "r+b") != 0 || f == NULL) {
		printf("Error: Cannot open file '%s' for writing.\n", currentFile);
		return;
	}

	if (hdr.isSorted && hdr.count > 0) {
		insertPos = hdr.count;
		for (i = 0; i < hdr.count; i++) {
			fseek(f, (long)sizeof(FileHeader) + (long)i * (long)sizeof(DiskRecord), SEEK_SET);
			fread_s(&curDr, sizeof(DiskRecord), sizeof(DiskRecord), 1, f);
			if (compareRecords(&newDr, &curDr, hdr.sortField, hdr.sortOrder) <= 0) {
				insertPos = i;
				break;
			}
		}

		for (i = hdr.count; i > insertPos; i--) {
			fseek(f, (long)sizeof(FileHeader) + (long)(i - 1) * (long)sizeof(DiskRecord), SEEK_SET);
			fread_s(&curDr, sizeof(DiskRecord), sizeof(DiskRecord), 1, f);
			fseek(f, (long)sizeof(FileHeader) + (long)i * (long)sizeof(DiskRecord), SEEK_SET);
			fwrite(&curDr, sizeof(DiskRecord), 1, f);
		}

		fseek(f, (long)sizeof(FileHeader) + (long)insertPos * (long)sizeof(DiskRecord), SEEK_SET);
		if (fwrite(&newDr, sizeof(DiskRecord), 1, f) != 1) {
			fclose(f);
			printf("Error: Failed to write record.\n");
			return;
		}

		hdr.count++;
		fseek(f, 0, SEEK_SET);
		fwrite(&hdr, sizeof(FileHeader), 1, f);
		fclose(f);

		printf("Record has been inserted at position %d preserving sort order.\n", insertPos + 1);
	}
	else {
		fseek(f, (long)sizeof(FileHeader) + (long)hdr.count * (long)sizeof(DiskRecord), SEEK_SET);
		if (fwrite(&newDr, sizeof(DiskRecord), 1, f) != 1) {
			fclose(f);
			printf("Error: Failed to write record.\n");
			return;
		}

		hdr.count++;
		fseek(f, 0, SEEK_SET);
		fwrite(&hdr, sizeof(FileHeader), 1, f);
		fclose(f);

		printf("Record has been successfully appended.\n");
	}
}

void opReadOneRecord(char* currentFile) {
	FileHeader hdr;
	int idx;
	FILE* f = NULL;
	DiskRecord dr;

	if (!ensureActiveValidFile(currentFile, &hdr)) return;

	if (hdr.count == 0) {
		printf("Error: File '%s' is empty. Nothing to read.\n", currentFile);
		return;
	}

	readIntRange("Enter the number of the record you want to read: ", 1, hdr.count, &idx);

	if (fopen_s(&f, currentFile, "rb") != 0 || f == NULL) {
		printf("Error: Cannot open file '%s'.\n", currentFile);
		return;
	}

	fseek(f, (long)sizeof(FileHeader) + (long)(idx - 1) * (long)sizeof(DiskRecord), SEEK_SET);
	if (fread_s(&dr, sizeof(DiskRecord), sizeof(DiskRecord), 1, f) != 1) {
		fclose(f);
		printf("Error: Failed to read record %d.\n", idx);
		return;
	}
	fclose(f);

	printSingleRecord(idx, &dr);
}

void opEditRecord(char* currentFile) {
	FileHeader hdr;
	int idx;
	record rec;
	DiskRecord dr;
	FILE* f = NULL;

	if (!ensureActiveValidFile(currentFile, &hdr)) return;

	if (hdr.count == 0) {
		printf("Error: File '%s' is empty. Nothing to edit.\n", currentFile);
		return;
	}

	readIntRange("Enter the number of the record you want to edit: ", 1, hdr.count, &idx);

	inputRecord(&rec);
	dr = toDiskRecord(&rec);
	freeRecord(&rec);

	if (fopen_s(&f, currentFile, "r+b") != 0 || f == NULL) {
		printf("Error: Cannot open file '%s' for editing.\n", currentFile);
		return;
	}

	fseek(f, (long)sizeof(FileHeader) + (long)(idx - 1) * (long)sizeof(DiskRecord), SEEK_SET);
	if (fwrite(&dr, sizeof(DiskRecord), 1, f) != 1) {
		fclose(f);
		printf("Error: Failed to update record %d.\n", idx);
		return;
	}

	if (hdr.count > 1) hdr.isSorted = 0;
	fseek(f, 0, SEEK_SET);
	fwrite(&hdr, sizeof(FileHeader), 1, f);
	fclose(f);

	printf("The record has been successfully changed.\n");
}

void opSortRecords(char* currentFile) {
	FileHeader hdr;
	int order, field, i, j;
	FILE* f = NULL;
	DiskRecord a, b;

	if (!ensureActiveValidFile(currentFile, &hdr)) return;

	if (hdr.count == 0) {
		printf("Error: File '%s' is empty. Nothing to sort.\n", currentFile);
		return;
	}

	readIntRange("Descending order: enter 1 | Ascending order: enter 2: ", 1, 2, &order);
	readIntRange("Sort by: 0 - region, 1 - area, 2 - population: ", 0, 2, &field);

	if (fopen_s(&f, currentFile, "r+b") != 0 || f == NULL) {
		printf("Error: Cannot open file '%s'.\n", currentFile);
		return;
	}

	for (i = 0; i < hdr.count - 1; i++) {
		for (j = 0; j < hdr.count - 1 - i; j++) {
			long posJ = (long)sizeof(FileHeader) + (long)j * (long)sizeof(DiskRecord);
			long posNext = posJ + (long)sizeof(DiskRecord);

			fseek(f, posJ, SEEK_SET);
			fread_s(&a, sizeof(DiskRecord), sizeof(DiskRecord), 1, f);
			fread_s(&b, sizeof(DiskRecord), sizeof(DiskRecord), 1, f);

			if (compareRecords(&a, &b, field, order) > 0) {
				fseek(f, posJ, SEEK_SET);
				fwrite(&b, sizeof(DiskRecord), 1, f);
				fseek(f, posNext, SEEK_SET);
				fwrite(&a, sizeof(DiskRecord), 1, f);
			}
		}
	}

	hdr.isSorted = 1;
	hdr.sortOrder = order;
	hdr.sortField = field;
	fseek(f, 0, SEEK_SET);
	fwrite(&hdr, sizeof(FileHeader), 1, f);
	fclose(f);

	printf("File has been successfully sorted.\n");
}

void opDeleteRecord(char* currentFile) {
	FileHeader hdr;
	int idx, i;
	FILE* f = NULL;
	DiskRecord dr;
	char tempFile[MAX_FILENAME + 8];
	FILE* ftmp = NULL;

	if (!ensureActiveValidFile(currentFile, &hdr)) return;

	if (hdr.count == 0) {
		printf("Error: File '%s' is empty. Nothing to delete.\n", currentFile);
		return;
	}

	readIntRange("Enter the number of the record you want to delete: ", 1, hdr.count, &idx);

	if (fopen_s(&f, currentFile, "rb") != 0 || f == NULL) {
		printf("Error: Cannot open file '%s'.\n", currentFile);
		return;
	}

	sprintf_s(tempFile, sizeof(tempFile), "%s.tmp", currentFile);
	if (fopen_s(&ftmp, tempFile, "wb") != 0 || ftmp == NULL) {
		fclose(f);
		printf("Error: Could not create temporary file.\n");
		return;
	}

	hdr.count--;
	if (hdr.count == 0) hdr.isSorted = 0;
	fwrite(&hdr, sizeof(FileHeader), 1, ftmp);

	fseek(f, sizeof(FileHeader), SEEK_SET);
	for (i = 0; i < hdr.count + 1; i++) {
		fread_s(&dr, sizeof(DiskRecord), sizeof(DiskRecord), 1, f);
		if (i != idx - 1) {
			fwrite(&dr, sizeof(DiskRecord), 1, ftmp);
		}
	}

	fclose(f);
	fclose(ftmp);

	remove(currentFile);
	rename(tempFile, currentFile);

	printf("Record %d has been successfully deleted.\n", idx);
}

void opInspectHeader(char* currentFile) {
	FileHeader hdr;
	const char* fields[] = { "Region", "Area", "Population" };

	if (!ensureActiveValidFile(currentFile, &hdr)) return;

	printf("\n--- File Header Info ('%s') ---\n", currentFile);
	printf("Signature   : %s (VALID)\n", hdr.signature);
	printf("Record count: %d\n", hdr.count);
	printf("Is sorted   : %s\n", hdr.isSorted ? "Yes" : "No");
	if (hdr.isSorted && hdr.count > 0) {
		printf("Sort field  : %s\n", fields[hdr.sortField]);
		printf("Sort order  : %s\n", (hdr.sortOrder == 1) ? "Descending (1)" : "Ascending (2)");
	}
}

void opSwitchFile(char* currentFile) {
	char fileName[MAX_FILENAME];
	FileHeader hdr;
	int opened = 0;

	do {
		if (!readFileName("Enter existing file name to open (or 0 to cancel): ", fileName, MAX_FILENAME)) {
			return;
		}
		if (validateFile(fileName, &hdr)) {
			strcpy_s(currentFile, MAX_FILENAME, fileName);
			printf("File '%s' successfully opened (%d records).\n", currentFile, hdr.count);
			opened = 1;
		}
	} while (!opened);
}

void printMenu(const char* currentFile) {
	printf("\n==============================================\n");
	printf("Active file: %s\n", currentFile[0] ? currentFile : "[None]");
	printf("File mode:                 Records mode:\n");
	printf("  1 - create file            6 - create (append) record\n");
	printf("  2 - delete file            7 - read all records\n");
	printf("  3 - open another file      8 - read specific record\n");
	printf("  4 - inspect FileHeader     9 - edit record\n");
	printf("  5 - sort records          10 - Exit the program\n");
	printf("==============================================\n");
}

int main() {
	char currentFile[MAX_FILENAME] = "";
	int choice = 0;

	while (choice != 10) {
		printMenu(currentFile);
		readIntRange("Choose option (1-10): ", 1, 10, &choice);

		switch (choice) {
		case 1: opCreateFile(currentFile); break;
		case 2: opDeleteFile(currentFile); break;
		case 3: opSwitchFile(currentFile); break;
		case 4: opInspectHeader(currentFile); break;
		case 5: opSortRecords(currentFile); break;
		case 6: opCreateRecord(currentFile); break;
		case 7: opReadAllRecords(currentFile); break;
		case 8: opReadOneRecord(currentFile); break;
		case 9: opEditRecord(currentFile); break;
		case 10: printf("Exiting program...\n"); break;
		}
	}
	return 0;
}