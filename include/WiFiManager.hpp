#include <WebServer.h>

enum class WiFiStatus {
    OK,
    UNSET,
    CONNECTION_FAILED,
    INIT_FAILED,
    UNKNOWN_FAILED
};

class WiFiManager {
private:
    static constexpr const char* html = R"rawliteral(
        <!DOCTYPE html>
        <html lang="ja">
        <head>
            <meta charset="UTF-8">
            <meta name="viewport" content="width=device-width, initial-scale=1">
            <title>日時計セットアップ</title>
        </head>
        <body>
            <h1>アラーム設定</h1>
            <h2>Wi-Fi設定</h2>
            <form id="wifiForm">
                <input type="text" name="ssid" placeholder="SSID">
                <input type="password" name="password" placeholder="Password">
                <button type="submit">保存</button>
            </form>
            <h3>現在値</h3>
            <p id="wifiNow"></p>

            <h2>光時刻設定</h2>
            <form id="alarmForm">
                <input type="number" min="0" max="23" step="1" name="hours" placeholder="HH">
                <input type="number" min="0" max="59" step="1" name="minutes" placeholder="MM">
                <button type="submit">保存</button>
            </form>
            <h3>現在値</h3>
            <p id="alarmNow"></p>

            <script>
            const wifinow = document.getElementById("wifiNow");
            const alarmnow = document.getElementById("alarmNow");

            document.getElementById("wifiForm").addEventListener("submit", async (event) => {
                event.preventDefault();

                const response = await fetch("/wifisave", {
                    method: "POST",
                    body: new FormData(event.target)
                });

                const result = await response.json();

                alert(result.message);
            });

            document.getElementById("alarmForm").addEventListener("submit", async (event) => {
                event.preventDefault();

                const response = await fetch("/alarmsave", {
                    method: "POST",
                    body: new FormData(event.target)
                });

                const result = await response.json();

                alert(result.message);
            });

            (async () => {
                const response_wifi = await fetch("/wifiget");
                if (!response_wifi.ok) throw new Error(`HTTP error (wifi): ${response_wifi.status}`);
                const result_wifi = await response_wifi.json();

                const response_alarm = await fetch("/alarmget");
                if (!response_alarm.ok) throw new Error(`HTTP error (alarm): ${response_alarm.status}`);
                const result_alarm = await response_alarm.json();

                wifiNow.textContent = `SSID: ${result_wifi.ssid}, Passwd: ${result_wifi.passwd}`;
                alarmNow.textContent = `HH: ${result_alarm.HH}, MM: ${result_alarm.MM}`;
            })();
            </script>
        </body>
        </html>
    )rawliteral";

public:
    static void beginSetting();
    static WiFiStatus begin();
    static WiFiStatus status();

    static void handleClient();

public:
    static bool isPageOpened;
    static WebServer server;

public:
    static constexpr const char* defaultSSID = "ESP-LIGHT-ALARM-0000";
    static constexpr const char* defaultPasswd = "0000";
};
