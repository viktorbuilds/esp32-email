#include <WiFi.h>
#include <ESP_Mail_Client.h>

const char* SSID     = "your-network-name";
const char* PASSWORD = "your-password";

// Gmail: Settings → Security → App Passwords → generate one.
// Requires 2-step verification to be enabled on your account.
#define SMTP_HOST "smtp.gmail.com"
#define SMTP_PORT 465
#define SENDER_EMAIL "your-address@gmail.com"
#define SENDER_PASSWORD "your-16-char-app-password"
#define RECIPIENT_EMAIL "recipient@example.com"

SMTPSession smtp;

void smtpCallback(SMTP_Status status) {
  Serial.println(status.info());
}

void setup() {
  Serial.begin(115200);
  delay(500);

  WiFi.begin(SSID, PASSWORD);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected. IP: " + WiFi.localIP().toString());

  smtp.debug(1);
  smtp.callback(smtpCallback);

  ESP_Mail_Session session;
  session.server.host_name = SMTP_HOST;
  session.server.port      = SMTP_PORT;
  session.login.email      = SENDER_EMAIL;
  session.login.password   = SENDER_PASSWORD;
  session.login.user_domain = "";

  SMTP_Message message;
  message.sender.name  = "ESP32";
  message.sender.email = SENDER_EMAIL;
  message.subject      = "Hello from ESP32";
  message.addRecipient("", RECIPIENT_EMAIL);
  message.text.content = "This was sent by an ESP32.";

  if (!smtp.connect(&session)) {
    Serial.println("Connect failed: " + smtp.errorReason());
    return;
  }

  if (!MailClient.sendMail(&smtp, &message)) {
    Serial.println("Send failed: " + smtp.errorReason());
  }

  smtp.closeSession();
}

void loop() {}
