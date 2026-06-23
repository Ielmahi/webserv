<?php

if ($_SERVER['REQUEST_METHOD'] !== 'POST') {
?>
<!DOCTYPE html>
<html>
<body>
    <h2>File Upload Test</h2>

    <form method="post" enctype="multipart/form-data">
        <input type="file" name="bigfile">
        <br><br>
        <input type="submit" value="Upload">
    </form>
</body>
</html>
<?php
    exit;
}

echo "Upload request received\n\n";

if (!isset($_FILES['bigfile'])) {
    die("ERROR: No file was uploaded.\n");
}

$file = $_FILES['bigfile'];

echo "Filename : " . $file['name'] . "\n";
echo "Filesize : " . $file['size'] . " bytes\n";
echo "Error    : " . $file['error'] . "\n";
echo "Temp file: " . $file['tmp_name'] . "\n\n";

if ($file['error'] !== UPLOAD_ERR_OK) {
    die("Upload failed. Error code: " . $file['error'] . "\n");
}

$uploadDir = __DIR__ . '/uploads';

if (!is_dir($uploadDir)) {
    mkdir($uploadDir, 0777, true);
}

$targetFile = $uploadDir . '/' . basename($file['name']);

if (move_uploaded_file($file['tmp_name'], $targetFile)) {
    echo "SUCCESS\n";
    echo "Saved to: " . $targetFile . "\n";
} else {
    echo "FAILED: Could not save uploaded file.\n";
}
?>