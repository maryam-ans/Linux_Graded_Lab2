#!/bin/bash

mkdir -p ../backup

processed=0
duplicates=0
backedup=0

find submissions -type f | while read file
do
processed=$((processed+1))

checksum=$(md5 -q "$file")

if grep -q "$checksum" ../checksums.txt 2>/dev/null
then
echo "Duplicate: $file" >> ../report.txt
duplicates=$((duplicates+1))
else
echo "$checksum" >> ../checksums.txt
cp "$file" ../backup/
echo "Backed up: $file" >> ../report.txt
backedup=$((backedup+1))
fi

done 2>> ../errors.log

echo "Files Processed: $processed" >> ../report.txt
echo "Duplicate Files: $duplicates" >> ../report.txt
echo "Files Backed Up: $backedup" >> ../report.txt