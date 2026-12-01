#include <ctime>
#include "time.h"
#include <iostream>
using namespace std;

// Bootsector is always placed at logical sector number zero
// read it in an array and access its members or read it into a struct and access through struct
struct BootSector_FAT16{
    unsigned char Jump[3]; // 3 bytes or 24 bits
    unsigned char OEM_identifier[8]; // 8 bytes or 64 bits
    unsigned short Bytes_per_Sector = 512; // 2 bytes
    unsigned char Sectors_per_Cluster = 1; // 1 byte
    unsigned short Reserved_Sectors; // 2 bytes
    unsigned char num_of_FATS; // 1 byte
    unsigned short num_of_root_directory_entries; // 2 bytes 
    unsigned short total_Sectors_logical_volume; // 2 bytes
    unsigned char media_Descriptor_type; // 1 byte 
    unsigned short Sectors_per_FAT; // 2 bytes 
    unsigned short Sectors_per_Track; // 2 bytes
    unsigned short sides_Storage_Media; // 2 bytes
    unsigned int num_of_Hidden_Sectors; // 4 bytes
    unsigned int large_Sector_Count; // 4 bytes

    unsigned char bios_drive_num; // 1 byte or 8 bits for the BIOS drive number
    unsigned char reserved1; // 8 bits for reserved future uses
    unsigned char boot_signature; // 1 byte or 8 bits for the boot signature 
    unsigned int  volume_id;// 4 bytes / 32 bits for the volume ID
    unsigned char volume_label[11]; // 11 bytes or 88 bits for the volume label
    unsigned char fat_type_label[8]; // 8 bytes or 16 bits for the FAT type label 
    unsigned char bootcode[448]; //  48 bytes 
    unsigned short boot_sector_signature ; // 2 bytes or 16 bits 

} __attribute__((packed)) BootSector_FAT16;

const unsigned int sector_size = 512; //size of a sector in bytes 
unsigned int active_cluster = 0; // the current active cluster number 
unsigned int first_fat_sector = 1; // the sector where FAT starts

unsigned char FAT_table[sector_size]; // 512 bytes per cluster which are chained together in the table
unsigned int fat_offset = active_cluster * 2; // current cluster to get offset of next cluster
unsigned int fat_sector = first_fat_sector + (fat_offset / sector_size);
unsigned int ent_offset = fat_offset % sector_size;

unsigned short table_value = *(unsigned short*)&FAT_table[ent_offset]; // info about next cluster in the chain


struct DirectoryEntry { 
    // tells us how to set up the FAT16 table (starting at the first cluster of the chain/file)
    // each directory entry is 32 bytes long and chains the blocks together for the file directory structure 

    // 32 total bytes or 256 bits per directory entry (Standard 8.3 filesystem format)
    unsigned char filename[11]; // 11 bytes or 88 bits per entry for the filename
    unsigned char attributes; // 1 byte
    unsigned char NT_reserved; // 1 byte 
    unsigned char creation_time; // 1 byte or 8 bits 
    unsigned short timecreated; // 2 bytes 
    unsigned short datecreated; // 2 bytes 
    unsigned short lastaccessed_date; // 2 bytes 
    unsigned short firstcluster_high; // 2 bytes or 16 bits for upper first cluster number.
    unsigned short lastmodifiedtime; // 2 bytes
    unsigned short lastmodifieddate; // 2 bytes 
    unsigned short firstcluster_low; // 2 bytes or 16 bits for lower first cluster number 
    unsigned int filesize; // 4 bytes or 32 bits for the file size 

};

unsigned int x = 0; // file entry count
signed int currentdirectory = -1; // current directory entry initilization

unsigned short findFreeCluster(){


 for(unsigned int i = 2; i < 0xFFFF; i++){ // Start at cluster 2 and increase until the end of the FAT16 table is reached

    unsigned int fat_offset = i * 2;
    unsigned int fat_sector = first_fat_sector + (fat_offset / sector_size);
    unsigned int ent_offset = fat_offset % sector_size;

    // FAT_table must contain the sector addressed by fat_sector before calling this function.
    unsigned short free_cluster = (unsigned short)(FAT_table[ent_offset] |
                                                   (FAT_table[ent_offset + 1] << 8));

    if (free_cluster == 0x0000){

        return (unsigned short)i; // the next free cluster
    } 
 
}

 return 0xFFFF; // no free cluster was found (end of FAT16 table reached) 

 }

 void SetFATEntry( unsigned short cluster, unsigned short value ){ // sets a cluster with the value of the next cluster

fat_offset = cluster * 2 // each cluster gets 2 bytes 
ent_offset = fat_offset % sector size; // Which FAT Sector has byte location

FAT_Table[ent_offset] = value & 0xFF; // FAT table entry (1st byte)
FAT_Table[ent_offset + 1] = (Value >> 8) & 0xFF; // FAT table entry (2nd byte) for a total of 2 bytes


 }

 unsigned short ReadFATEntry (unsigned short cluster){ // returns the value at a cluster

    unsigned int fat_offset = cluster * 2; 
    unsigned int ent_offset = fat_offset % sector_size;

    return FAT_Table[ent_offset] |
           FAT_Table[ent_offset + 1] >> 8;


 }



 
class Filesystem {

DirectoryEntry Directory_entry[512];

// Commands to modify the files 

void CreateFile(unsigned char name[11]){ 


for(int i = 0; i < 11; i++){ // sets the name of file (traverses the name array inputed to set the file.entry name)
Directory_entry[x].filename[i] = name[i];
}

Directory_entry[x].attributes = 0x20; 
Directory_entry[x].NT_reserved = 0x00;
Directory_entry[x].firstcluster_high = 0x0000;
Directory_entry[x].filesize = filesize; //size of file

Directory_entry[x].firstcluster_low = 0; // starting cluster initilzed to 0 so FAT knows its a free cluster to use

Directory_entry[x].creation_time = 0x00; 
Directory_entry[x].timecreated = 0x0000; 
Directory_entry[x].datecreated = 0x0000;
Directory_entry[x].lastaccessed_date = 0x0000;

x++; // for the next file to be created

}

// size is in bytes

void WriteFile( unsigned char name[11], unsigned int size, unsigned char* text ){
  
   bool Found = true; //initally the name found is true
   signed int currentdirectorysave = -1;

for(int i = 0; i < 512; i++){ // total directory entries 

  Found = true; //initally the name found is true
  currentdirectorysave = -1;

    
    for(int k = 0; k < 11; k++){ // increment for the name comparison

    if( Directory_entry[i].filename[k] != name[k] ){ // if the directory entry doesnt have the name then set to false else its true
        
        Found = false; 
        break;

    }

  } 

  if(Found == true){  // True the whole time

    currentdirectorysave = i;
    currentdirectory = currentdirectorysave; // set the current directory to the correctly saved index 
    break;

    }

}

Directory_entry[currentdirectory].firstcluster_low = findFreeCluster(); // finds a free cluster to use for lower
unsigned short currentcluster = Directory_entry[currentdirectory].firstcluster_low; // lower 16 bits is used for current directory
unsigned int clusters_needed = 1; // 1 cluster needed for one FAT entry (16 bits per entry)

if(size > 512){ // size is greater than 512 bytes 

    clusters_needed = 1 + (size / 512); // 512 bytes per cluster or sector size per cluster

}

if(clusters_needed > 1){ // if clusters needed is greater than 1, create a chain

for(int cluster = 1; cluster < clusters_needed; cluster++){ // based on the clusters needed or size of the text, Its connecting the clusters together like chains

unsigned short nextcluster = findFreeCluster();
SETFATEntry(current cluster, nextcluster);

currentcluster = nextcluster;

}

}

// After the loop the last cluster will be the current and point to the end (EOF)
SetFATEntry(currentcluster, 0xFFFF); // 0xFFFF means end of the chain


}

char* ReadFile(unsigned char name[11]){

 bool Found1 = true; //initally the name found is true
 signed int currentdirectorysave1 = -1;

for(int i = 0; i < 512; i++){ // total directory entries 

  Found1 = true; //initally the name found is true
  currentdirectorysave1 = -1;

    
    for(int k = 0; k < 11; k++){ // increment for the name comparison

    if( Directory_entry[i].filename[k] != name[k] ){ // if the directory entry doesnt have the name then set to false else its true
        
        Found1 = false; 
        break;

    }

  } 

  if(Found1 = true){  // True the whole time

    currentdirectorysave1 = i;
    currentdirectory = currentdirectorysave1; // set the current directory to the correctly saved index 
    break;

    }

}

unsigned short currentcluster = Directory_entry[currentdirectory].firstcluster_low;


if(currentcluster != 0xFFFF){ // goes through the chain of clusters until the end

ReadFATEntry(currentcluster);
unsigned short NextclusterRead = ReadFATEntry(currentcluster);
ReadFATEntry(NextClusterRead);

currentcluster = NextClusterRead;

}

}

void DeleteFile(){

 bool Found2 = true; //initally the name found is true
 signed int currentdirectorysave2 = -1;

for(int i = 0; i < 512; i++){ // total directory entries 

  Found2 = true; //initally the name found is true
  currentdirectorysave2 = -1;

    
    for(int k = 0; k < 11; k++){ // increment for the name comparison

    if( Directory_entry[i].filename[k] != name[k] ){ // if the directory entry doesnt have the name then set to false else its true
        
        Found2 = false; 
        break;

    }

  } 

  if(Found2 = true){  // True the whole time

    currentdirectorysave2 = i;
    currentdirectory = currentdirectorysave2; // set the current directory to the correctly saved index 
    break;

    }

}

unsigned short currentcluster = Directory_entry[currentdirectory].firstcluster_low;


while(currentcluster != 0xFFFF){ // goes through the chain of clusters until the end

ReadFATEntry(currentcluster);
unsigned short NextclusterRead = ReadFATEntry(currentcluster);
ReadFATEntry(NextClusterRead);
SetFATEntry(currentcluster,0x0000); 


currentcluster = NextClusterRead;
SetFATEntry(NextClusterRead,0x0000); // could be 0xE5 (deleted) or 0x00 (unused). Im using 0x00 so itll be easier to create new clusters

}

SetFATEntry(currentcluster,0x0000);   // at the end set current/last to be 0 as well


}

void ListFiles(){

    for(int i = 0; i < 512; i++){ // 512 entries for Directory entries

        if( Directory_entry[i].filename != 0x00 && Directory_entry[i].filename != 0xE5){  // prints out all important information for files that exist (not unsued and not deleted)

        cout >> " Filename: ";

         for(int k = 0; k < 11; k++){

        cout >> Directory_entry[i].filename[k]; }

        cout >> " Creation time: " >> Directory_entry[i].creation_time;
        cout >> " Time created: " >> Directory_entry[i].timecreated;
        cout >> " Date created: " >> Directory_entry[i].datecreated;
        cout >> " Last Accessed Date: " >> Directory_entry[i].lastaccessed_date;
        cout >> " Filesize: " >> Directory_entry[i].filesize;
        cout >> "\n";

      }
           
    }

   
}

public:

Filesystem(){
    int n = sizeof(BootSector_FAT16);
    std::cout << n;
}

};

