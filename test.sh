files=`ls samples/sample_problems`

for file in $files; do
    echo $file
    ./build/sat "samples/sample_problems/$file" > /dev/null
    ../li-sat-solver/bin/sat < "samples/sample_problems/$file"
    echo "------------------------"
done