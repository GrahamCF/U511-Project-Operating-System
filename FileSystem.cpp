#include <ctime>
#include "time.h"

// Bootsector is always placed at logical sector number zero
// read it in an array and access its members or read it into a struct and access through struct
struct BootSector_FAT16{

    unsigned char bios_drive_num; // 1 byte or 8 bits for the BIOS drive number
    unsigned char reserved1; // 8 bits for reserved future uses
    unsigned char boot_signature; // 1 byte or 8 bits for the boot signature 
    unsigned int  volume_id;// 4 bytes / 32 bits for the volume ID
    unsigned char volume_label[11]; // 11 bytes or 88 bits for the volume label
    unsigned char fat_type_label[8]; // 8 bytes or 16 bits for the FAT type label 
    unsigned char bootcode[448]; // 448 bytes 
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

 
class Filesystem {


// Commands to modify the files 

void CreateFile(unsigned char name[11], unsigned int filesize){

if (filesize > 0xFFFFFFFF){ //4 bytes or 32 bits
    "File size exceeded Maximum size of 4GB";
}   

signed short free_cluster = 0xFFFF; // invalid cluster by default

if ( (findFreeCluster() != 0xFFFF) ){ // if there is a free cluster set, if not skip

free_cluster = findFreeCluster(); // next free cluster is what the first_cluster will start at for this new file 

} 
else {

    "No free clusters available to create a new file";
}

DirectoryEntry newFile{};

for(int i = 0; i < 11; i++){ // sets the name of file (traverses the name array inputed to set the file.entry name)
    newFile.filename[i] = name[i];
}

newFile.attributes = 0x20; 
newFile.NT_reserved = 0x00;
newFile.firstcluster_high = 0x0000;
newFile.filesize = filesize; //size of file

newFile.firstcluster_low = free_cluster; // starting cluster 

newFile.creation_time = 0x00; 
newFile.timecreated = 0x0000; 
newFile.datecreated = 0x0000;
newFile.lastaccessed_date = 0x0000;

}

void WriteFile(){}

void ReadFile(){}

void DeleteFile(){}

void ListFiles(){}

};
