<?php
echo "Content-Type: text/html\r\n\r\n";

$method = isset($_SERVER["REQUEST_METHOD"]) ? $_SERVER["REQUEST_METHOD"] : "UNKNOWN";
$query = isset($_SERVER["QUERY_STRING"]) ? $_SERVER["QUERY_STRING"] : "";
$time = date("Y-m-d H:i:s");

echo "<!DOCTYPE html>\n";
echo "<html lang=\"en\">\n";
echo "<head>\n";
echo "  <meta charset=\"UTF-8\">\n";
echo "  <title>PHP CGI Big Test</title>\n";
echo "  <style>\n";
echo "    body { font-family: Arial, sans-serif; margin: 40px; background: #f5f7fb; color: #1f2937; }\n";
echo "    h1 { color: #0f766e; }\n";
echo "    .box { background: white; border: 1px solid #d1d5db; padding: 20px; margin: 18px 0; }\n";
echo "    table { border-collapse: collapse; width: 100%; background: white; }\n";
echo "    th, td { border: 1px solid #d1d5db; padding: 8px 10px; text-align: left; }\n";
echo "    th { background: #e5e7eb; }\n";
echo "    code { background: #e5e7eb; padding: 2px 5px; }\n";
echo "  </style>\n";
echo "</head>\n";
echo "<body>\n";
echo "  <h1>PHP CGI Big Test Page</h1>\n";
echo "  <div class=\"box\">\n";
echo "    <p>If you can see this page, PHP CGI executed and Webserv delivered the CGI response to the browser.</p>\n";
echo "    <p><strong>Request method:</strong> " . htmlspecialchars($method) . "</p>\n";
echo "    <p><strong>Query string:</strong> " . htmlspecialchars($query) . "</p>\n";
echo "    <p><strong>Generated at:</strong> " . htmlspecialchars($time) . "</p>\n";
echo "  </div>\n";

echo "  <div class=\"box\">\n";
echo "    <h2>Large Body Section</h2>\n";
for ($i = 1; $i <= 40; $i++) {
    echo "    <p>Paragraph " . $i . ": this repeated content makes the CGI response bigger, so you can test that Webserv reads all CGI output and sends the full response to the client.</p>\n";
}
echo "  </div>\n";

echo "  <h2>Generated Table</h2>\n";
echo "  <table>\n";
echo "    <tr><th>#</th><th>Name</th><th>Status</th><th>Value</th></tr>\n";
for ($i = 1; $i <= 100; $i++) {
    $status = ($i % 2 == 0) ? "even row" : "odd row";
    echo "    <tr><td>" . $i . "</td><td>CGI item " . $i . "</td><td>" . $status . "</td><td>" . ($i * 7) . "</td></tr>\n";
}
echo "  </table>\n";

echo "  <div class=\"box\">\n";
echo "    <h2>How to test</h2>\n";
echo "    <p>Use <code>curl -i http://127.0.0.1:8081/test.php</code> or open this URL in your browser.</p>\n";
echo "  </div>\n";
echo "</body>\n";
echo "</html>\n";
?>
