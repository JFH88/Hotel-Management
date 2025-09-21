#include <stdio.h>
#include <stdlib.h>

const int TOTALDATA = 3939;

struct record
{
	char location[31];
	char city[21];
	long int price;
	int room;
	int bathroom;
	int carpark;
	char type[21];
	char furnish[21];
};

void header();
int strlength(char *str);
int strchek(char *str);
void strAppend(char *str, int strLength, char *str2, int str2Length);
int strComp(char *str, char *str2);
void strToUpper(char *str);
void strSalin(char *str1, char *str2);
void swapStruct(struct record *a, struct record *b);
void sort(struct record *arr, char *criteria);
void display();
void selectRow();
void sortBy();
void expor();
void mainMenu();
int pilihMainMenu();
void operation();

int main()
{
	operation();
	
	return 0;
}

void header()
{
	printf("Location\t\t   City\t\t\tPrice\t\tRooms\tBathroom\tCarpark\tType\t\tFurnish\n");
}

int strlength(char *str)
{
	int i;
	while(str[i] != '\0')
	{
		i++;
	}
	
	return i;
}

void strAppend(char *str, int strLength, char *str2, int str2Length)
{
	int i,j;
	for(i=strLength, j=0 ; j<str2Length ; i++,j++)
	{
		str[i] = str2[j];
	}
	str[i] = '\0';
}

int strComp(char *str, char *str2)
{
	int i=0;
	while(str[i] != '\0' && str2[i] != '\0')
	{
		if(str[i] > str2[i])
		{
			return 1;
		}
		else if(str[i] < str2[i])
		{
			return -1;
		}
		else if( str[i+1] == '\0' && str2[i+1] != '\0' )
		{
			return -1;
		}
		else if( str[i+1] != '\0' && str2[i+1] == '\0' )
		{
			return 1;
		}
		i++;
	}
	return 0;
}

void strToUpper(char *str)
{
	int i=0;
	while(str[i] != '\0')
	{
		if(str[i]>=97 && str[i]<=122)
		{
			str[i]-=32;
		}
		i++;
	}
}

void spaceToStrip(char *str)
{
	int i=0;
	while(str[i] != '\0')
	{
		if(str[i] == ' ')
		{
			str[i] = '-';
		}
		i++;
	}
}

void strSalin(char *str1, char *str2)
{
	int i=0;
	while(str2[i] != '\0')
	{
		str1[i] = str2[i];
		i++;
	}
	str1[i] = '\0';
}

void swap(struct record *a, struct record *b)
{
	struct record temp = *a;
	*a = *b;
	*b = temp;
}

void sort(struct record *arr, char *criteria)
{
	int i,j;
	
	if( strComp(criteria, "Location")==0 )
	{
		for(i=0;i<TOTALDATA;i++)
		{
			for(j=0;j<TOTALDATA-i;j++)
			{
				if( strComp(arr[j].location,arr[j+1].location) < 0 )
				{
					swap(&arr[j], &arr[j+1]);
				}
			}
		}
	}
	else if( strComp(criteria, "City")==0 )
	{
		for(i=0;i<TOTALDATA;i++)
		{
			for(j=0;j<TOTALDATA-i;j++)
			{
				if( strComp(arr[j].city,arr[j+1].city) < 0 )
				{
					swap(&arr[j], &arr[j+1]);
				}
			}
		}
	}
	else if( strComp(criteria, "Price")==0 )
	{
		for(i=0;i<TOTALDATA;i++)
		{
			for(j=0;j<TOTALDATA-i;j++)
			{
				if( arr[j].price < arr[j+1].price )
				{
					swap(&arr[j], &arr[j+1]);
				}
			}
		}
	}
	else if( strComp(criteria, "Rooms")==0 )
	{
		for(i=0;i<TOTALDATA-1;i++)
		{
			for(j=0;j<TOTALDATA-i;j++)
			{
				if( arr[j].room < arr[j+1].room )
				{
					swap(&arr[j], &arr[j+1]);
				}
			}
		}
	}
	else if( strComp(criteria, "Bathroom")==0 )
	{
		for(i=0;i<TOTALDATA-1;i++)
		{
			for(j=0;j<TOTALDATA-i;j++)
			{
				if( arr[j].bathroom < arr[j+1].bathroom )
				{
					swap(&arr[j], &arr[j+1]);
				}
			}
		}
	}
	else if( strComp(criteria, "Carpark")==0 )
	{
		for(i=0;i<TOTALDATA-1;i++)
		{
			for(j=0;j<TOTALDATA-i;j++)
			{
				if( arr[j].carpark < arr[j+1].carpark )
				{
					swap(&arr[j], &arr[j+1]);
				}
			}
		}
	}
	else if( strComp(criteria, "Type")==0 )
	{
		for(i=0;i<TOTALDATA-1;i++)
		{
			for(j=0;j<TOTALDATA-i;j++)
			{
				if( strComp(arr[j].type,arr[j+1].type) < 0 )
				{
					swap(&arr[j], &arr[j+1]);
				}
			}
		}
	}
	else if( strComp(criteria, "Furnish")==0 )
	{
		for(i=0;i<TOTALDATA-1;i++)
		{
			for(j=0;j<TOTALDATA-i;j++)
			{
				if( strComp(arr[j].furnish,arr[j+1].furnish) < 0 )
				{
					swap(&arr[j], &arr[j+1]);
				}
			}
		}
	}
	else
	{
		printf("Column name not found\n");
	}
}

void display()
{
	FILE *file = fopen("file.csv", "r");
	
	if(file == NULL)
	{
		printf("Failed to open the file to read the record\n");
	}
	else
	{
		unsigned int dataRow=0;
		printf("Number of rows: ");
		scanf("%d", &dataRow);
		if(dataRow>TOTALDATA)
		{
			dataRow = TOTALDATA-1;
		}
		int jumlahData = 0, record=0;
		struct record data;
		header();
		char c;
		for(c=getc(file); c!='\n'; c=getc(file)) {}
		do{
			jumlahData = fscanf(file, "%[^,],%[^,],%ld,%d,%d,%d,%[^,],%s\n",
			data.location, data.city, &data.price, &data.room, &data.bathroom, &data.carpark, data.type, data.furnish);
			if(jumlahData != 8 && !feof(file))
			{
				printf("something wrong(probably format) in record number %d\n", record);
				break;
			}
			else
			{
				if(record == 0)
				{
					record++;
				}
				else
				{
					printf("%-24s   %-21s%-16ld%-8d%-16d%-8d%-16s%-15s\n", 
					data.location, data.city, data.price, data.room, data.bathroom, data.carpark, data.type, data.furnish);
					record++;
				}
			}
		}while(record<=dataRow);
		
		fclose(file);
	}
}

void sortBy()
{
	FILE *file = fopen("file.csv", "r");
	
	if(file == NULL)
	{
		printf("failed to open the file to choose the row\n");
	}
	else
	{
		int jumlahData = 0, dataFound = 0, record = 0;
		char colName[21];
		printf("Choose column: ");
		fflush(stdin);
		scanf("%s", colName);
		
		char method[5];
		printf("Sort ascending(asc) or descending(desc)? ");
		fflush(stdin);
		scanf("%s", method);
		
		struct record data, dataSaved[TOTALDATA];
		char c;
		for(c=getc(file);c!='\n';c=getc(file)) {}
		header();
		do{
			jumlahData = fscanf(file, "%[^,],%[^,],%ld,%d,%d,%d,%[^,],%s\n",
			data.location, data.city, &data.price, &data.room, &data.bathroom, &data.carpark, data.type, data.furnish);
			if(jumlahData != 8 && !feof(file))
			{
				printf("something wrong(probably format) in record number %d\n", record);
				break;
			}
			else
			{
				strSalin(dataSaved[record].location, data.location);
				strSalin(dataSaved[record].city, data.city);
				dataSaved[record].price = data.price;
				dataSaved[record].room = data.room;
				dataSaved[record].bathroom = data.bathroom;
				dataSaved[record].carpark = data.carpark;
				strSalin(dataSaved[record].type, data.type);
				strSalin(dataSaved[record].furnish, data.furnish);
				record++;
			}
		}while( !feof(file) );
		
		sort(dataSaved, colName);
		
		int i;
		if( strComp(method, "desc") )
		{
			for(i=record-1;i>=0;i--)
			{
				printf("%-24s   %-21s%-16ld%-8d%-16d%-8d%-16s%-15s\n", dataSaved[i].location, dataSaved[i].city, 
				dataSaved[i].price, dataSaved[i].room, dataSaved[i].bathroom, dataSaved[i].carpark, dataSaved[i].type, dataSaved[i].furnish);
			}
		}
		else if( strComp(method, "asc") )
		{
			for(i=0;i<record;i++)
			{
				printf("%-24s   %-21s%-16ld%-8d%-16d%-8d%-16s%-15s\n", dataSaved[i].location, dataSaved[i].city, 
				dataSaved[i].price, dataSaved[i].room, dataSaved[i].bathroom, dataSaved[i].carpark, dataSaved[i].type, dataSaved[i].furnish);
			}
		}
	}
	
	fclose(file);
}

void selectRow()
{
	FILE *file = fopen("file.csv", "r");
	
	if(file == NULL)
	{
		printf("failed to open the file to select by row\n");
	}
	else
	{
		char colName[21];
		printf("Choose column: ");
		fflush(stdin);
		scanf("%[^\n]", &colName);
		
		char dataName[21];
		printf("What data do you want to find? ");
		fflush(stdin);
		scanf("%[^\n]", &dataName);
		
		int jumlahData = 0, record=0, dataFound=0;
		struct record data;
		char c;
		for(c=getc(file);c!='\n';c=getc(file)) {}
		do{ 
			jumlahData = fscanf(file, "%[^,],%[^,],%ld,%d,%d,%d,%[^,],%s\n",
			data.location, data.city, &data.price, &data.room, &data.bathroom, &data.carpark, data.type, data.furnish);
			if(jumlahData != 8 && !feof(file))
			{
				printf("something wrong(probably format) in record number %d\n", record);
				break;
			}
			else
			{
				if( strComp(colName, "Location")==0 )
				{
					if( strComp(data.location, dataName)==0 && dataFound == 0 )
					{
						printf("Data found. Detail of data:\n");
						header();
						printf("%-24s   %-21s%-16ld%-8d%-16d%-8d%-16s%-15s\n", 
						data.location, data.city, data.price, data.room, data.bathroom, data.carpark, data.type, data.furnish);
						dataFound = 1;
					}
					else if( strComp(data.location, dataName)==0 )
					{
						printf("%-24s   %-21s%-16ld%-8d%-16d%-8d%-16s%-15s\n", 
						data.location, data.city, data.price, data.room, data.bathroom, data.carpark, data.type, data.furnish);
					}
				}
				else if( strComp(colName, "City")==0 )
				{
					if( strComp(data.city, dataName)==0 && dataFound == 0 )
					{
						printf("Data found. Detail of data:\n");
						header();
						printf("%-24s   %-21s%-16ld%-8d%-16d%-8d%-16s%-15s\n", 
						data.location, data.city, data.price, data.room, data.bathroom, data.carpark, data.type, data.furnish);
						dataFound = 1;
					}
					else if( strComp(data.city, dataName)==0 )
					{
						printf("%-24s   %-21s%-16ld%-8d%-16d%-8d%-16s%-15s\n", 
						data.location, data.city, data.price, data.room, data.bathroom, data.carpark, data.type, data.furnish);
					}
				}
				else if ( strComp(colName, "Price")==0 )
				{
					long int dataNameLong = atol(dataName);
					if( data.price == dataNameLong && dataFound == 0 )
					{
						printf("Data found. Detail of data:\n");
						header();
						printf("%-24s   %-21s%-16ld%-8d%-16d%-8d%-16s%-15s\n", 
						data.location, data.city, data.price, data.room, data.bathroom, data.carpark, data.type, data.furnish);
						dataFound = 1;
					}
					else if( data.price == dataNameLong )
					{
						printf("%-24s   %-21s%-16ld%-8d%-16d%-8d%-16s%-15s\n", 
						data.location, data.city, data.price, data.room, data.bathroom, data.carpark, data.type, data.furnish);
					}
				}
				else if( strComp(colName, "Rooms")==0 )
				{
					int dataNameInt = atoi(dataName);
					if( data.room == dataNameInt && dataFound == 0 )
					{
						printf("Data found. Detail of data:\n");
						header();
						printf("%-24s   %-21s%-16ld%-8d%-16d%-8d%-16s%-15s\n", 
						data.location, data.city, data.price, data.room, data.bathroom, data.carpark, data.type, data.furnish);
						dataFound = 1;
					}
					else if( data.room == dataNameInt )
					{
						printf("%-24s   %-21s%-16ld%-8d%-16d%-8d%-16s%-15s\n", 
						data.location, data.city, data.price, data.room, data.bathroom, data.carpark, data.type, data.furnish);
					}
				}
				else if( strComp(colName, "Bathroom")==0 )
				{
					int dataNameInt = atoi(dataName);
					if( data.bathroom == dataNameInt && dataFound == 0 )
					{
						printf("Data found. Detail of data:\n");
						header();
						printf("%-24s   %-21s%-16ld%-8d%-16d%-8d%-16s%-15s\n", 
						data.location, data.city, data.price, data.room, data.bathroom, data.carpark, data.type, data.furnish);
						dataFound = 1;
					}
					else if( data.bathroom == dataNameInt )
					{
						printf("%-24s   %-21s%-16ld%-8d%-16d%-8d%-16s%-15s\n", 
						data.location, data.city, data.price, data.room, data.bathroom, data.carpark, data.type, data.furnish);
					}
				}
				else if( strComp(colName, "Carpark")==0 )
				{
					int dataNameInt = atoi(dataName);
					if( data.carpark == dataNameInt && dataFound == 0 )
					{
						printf("Data found. Detail of data:\n");
						header();
						printf("%-24s   %-21s%-16ld%-8d%-16d%-8d%-16s%-15s\n", 
						data.location, data.city, data.price, data.room, data.bathroom, data.carpark, data.type, data.furnish);
						dataFound = 1;
					}
					else if( data.carpark == dataNameInt )
					{
						printf("%-24s   %-21s%-16ld%-8d%-16d%-8d%-16s%-15s\n", 
						data.location, data.city, data.price, data.room, data.bathroom, data.carpark, data.type, data.furnish);
					}
				}
				else if( strComp(colName, "Type")==0 )
				{
					if( strComp(data.type, dataName)==0 && dataFound == 0 )
					{
						printf("Data found. Detail of data:\n");
						header();
						printf("%-24s   %-21s%-16ld%-8d%-16d%-8d%-16s%-15s\n", 
						data.location, data.city, data.price, data.room, data.bathroom, data.carpark, data.type, data.furnish);
						dataFound = 1;
					}
					else if( strComp(data.type, dataName)==0 )
					{
						printf("%-24s   %-21s%-16ld%-8d%-16d%-8d%-16s%-15s\n", 
						data.location, data.city, data.price, data.room, data.bathroom, data.carpark, data.type, data.furnish);
					}
				}
				else if( strComp(colName, "Furnish")==0 )
				{
					if( strComp(data.furnish, dataName)==0 && dataFound == 0 )
					{
						printf("Data found. Detail of data:\n");
						header();
						printf("%-24s   %-21s%-16ld%-8d%-16d%-8d%-16s%-15s\n", 
						data.location, data.city, data.price, data.room, data.bathroom, data.carpark, data.type, data.furnish);
						dataFound = 1;
					}
					else if( strComp(data.furnish, dataName)==0 )
					{
						printf("%-24s   %-21s%-16ld%-8d%-16d%-8d%-16s%-15s\n", 
						data.location, data.city, data.price, data.room, data.bathroom, data.carpark, data.type, data.furnish);
					}
				}
			}
		}while( !feof(file) );
		if(dataFound == 0)
		{
			printf("Data not found!\n");
		}
	}
	
	fclose(file);
}

void expor()
{
	FILE *file = fopen("file.csv", "r");
	
	if(file == NULL)
	{
		printf("failed to open the file to export the record\n");
	}
	else
	{
		char fileName[51];
		printf("File name: ");
		fflush(stdin);
		gets(fileName);
		int strLength = strlength(fileName);
		strAppend(fileName, strLength, ".csv", 4);
		
		FILE *fileNew = fopen(fileName, "w");
		
		if(fileNew == NULL)
		{
			printf("failed to create the new file\n");
		}
		else
		{
			int jumlahData = 0, record=0;
			struct record data;
			char c;
			for(c=getc(file);c!='\n';c=getc(file)) {}
			fprintf(fileNew, "Location\t\tCity\t\tPrice\tRooms\tBathroom\tCarpark\tType\tFurnish\n");
			do{
				jumlahData = fscanf(file, "%[^,],%[^,],%ld,%d,%d,%d,%[^,],%s\n",
				data.location, data.city, &data.price, &data.room, &data.bathroom, &data.carpark, data.type, data.furnish);
				if(jumlahData != 8 && !feof(file))
				{
					printf("something wrong(probably format) in record number %d\n", record);
					break;
				}
				else
				{
					fprintf(fileNew, "%-24s   %-21s%-16ld%-8d%-16d%-8d%-16s%-15s\n", 
					data.location, data.city, data.price, data.room, data.bathroom, data.carpark, data.type, data.furnish);
					record++;
				}
			}while(!feof(file));
		}
		
		fclose(fileNew);
	}
	
	fclose(file);
}

void mainMenu()
{
	printf("What do you want to do?\n");
	printf("1. Display data\n");
	printf("2. Search data\n");
	printf("3. Sort data\n");
	printf("4. Export data\n");
	printf("5. Exit\n");
	printf("Your choice: ");
}

int pilihMainMenu()
{
	int pilih;
	mainMenu();
	scanf("%d", &pilih);
	
	return pilih;
}

void operation()
{
	int pilihan = pilihMainMenu();
	switch(pilihan)
	{
		case 1:
			display();
			break;
		case 2:
			selectRow();
			break;
		case 3:
			sortBy();
			break;
		case 4:
			expor();
			break;
		case 5:
			break;
		default:
			printf("Number of operation is not detected\n");
	}
}
