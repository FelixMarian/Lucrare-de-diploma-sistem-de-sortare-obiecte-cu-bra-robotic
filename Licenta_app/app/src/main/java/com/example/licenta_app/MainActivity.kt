package com.example.licenta_app

import android.content.Context
import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.compose.foundation.background
import androidx.compose.foundation.border
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.foundation.verticalScroll
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.platform.LocalContext
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.delay
import kotlinx.coroutines.withContext
import java.net.HttpURLConnection
import java.net.URL

class MainActivity : ComponentActivity() {

    /*********************************************************************
     *    FUNCTION NAME: onCreate
     *
     *    DESCRIPTION: Initializes the Android activity and loads the
     *                 Jetpack Compose user interface.
     **********************************************************************/
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContent {
            LicentaApp()
        }
    }
}

/*********************************************************************
 *    FUNCTION NAME: LicentaApp
 *
 *    DESCRIPTION: Main composable function of the mobile application.
 *                 It handles the ESP32 connection, user interface,
 *                 color configuration, start/stop commands and statistics.
 **********************************************************************/
@Composable
fun LicentaApp() {
    val context = LocalContext.current
    val prefs = context.getSharedPreferences("app_config", Context.MODE_PRIVATE)
    val scrollState = rememberScrollState()

    var esp32Ip by remember {
        mutableStateOf(
            prefs.getString("esp32_ip", "192.168.137.50") ?: "192.168.137.50"
        )
    }

    var showIpDialog by remember { mutableStateOf(false) }
    var ipInput by remember { mutableStateOf(esp32Ip) }

    var connected by remember { mutableStateOf(false) }
    var buttonsEnabled by remember { mutableStateOf(false) }

    var configStep by remember { mutableStateOf(1) }
    var waitingForConfirmation by remember { mutableStateOf(false) }
    var started by remember { mutableStateOf(false) }
    var lastHeartbeatTime by remember { mutableStateOf(0L) }

    var color1Box by remember { mutableStateOf(Color.DarkGray) }
    var color2Box by remember { mutableStateOf(Color.DarkGray) }
    var color3Box by remember { mutableStateOf(Color.DarkGray) }

    var color1Count by remember { mutableStateOf(0) }
    var color2Count by remember { mutableStateOf(0) }
    var color3Count by remember { mutableStateOf(0) }
    var unknownCount by remember { mutableStateOf(0) }

    val allColorsConfigured = configStep > 3

    /*********************************************************************
     *    FUNCTION NAME: receiveHeartbeat
     *
     *    DESCRIPTION: Processes the heartbeat message received from ESP32.
     *                 If the heartbeat is valid, the application marks
     *                 the connection as active.
     **********************************************************************/
    fun receiveHeartbeat(message: Int) {
        if (message == 0x001) {
            connected = true
            buttonsEnabled = true
            lastHeartbeatTime = System.currentTimeMillis()
        }
    }

    /*********************************************************************
     *    FUNCTION NAME: receiveMessage
     *
     *    DESCRIPTION: Processes messages received from ESP32. The message
     *                 can represent either an RGB color used for
     *                 configuration or a sorting result code.
     **********************************************************************/
    fun receiveMessage(message: String) {
        val rgbColor = parseRgbColor(message)

        if (rgbColor != null && waitingForConfirmation) {
            when (configStep) {
                1 -> {
                    color1Box = rgbColor
                    configStep = 2
                }

                2 -> {
                    color2Box = rgbColor
                    configStep = 3
                }

                3 -> {
                    color3Box = rgbColor
                    configStep = 4
                }
            }

            waitingForConfirmation = false
            return
        }

        val intMessage = parseHexMessage(message)

        when (intMessage) {
            0x040 -> color1Count++
            0x080 -> color2Count++
            0x100 -> color3Count++
            0x200 -> unknownCount++
        }
    }

    LaunchedEffect(esp32Ip) {
        connected = false
        buttonsEnabled = false
        lastHeartbeatTime = 0L

        while (true) {
            val heartbeat = readHeartbeatFromEsp32(esp32Ip)
            if (heartbeat != null) {
                receiveHeartbeat(heartbeat)
            }

            val message = readMessageFromEsp32(esp32Ip)
            if (!message.isNullOrEmpty()) {
                receiveMessage(message)
            }

            if (lastHeartbeatTime != 0L &&
                System.currentTimeMillis() - lastHeartbeatTime > 6000
            ) {
                connected = false
                buttonsEnabled = false
            }

            delay(1000)
        }
    }

    MaterialTheme(
        colorScheme = darkColorScheme(
            background = Color(0xFF0F111A),
            surface = Color(0xFF1A1D29),
            primary = Color(0xFF7C4DFF)
        )
    ) {
        Column(
            modifier = Modifier
                .fillMaxSize()
                .background(Color(0xFF0F111A))
                .verticalScroll(scrollState)
                .padding(start = 25.dp, end = 25.dp, top = 65.dp, bottom = 25.dp),
            horizontalAlignment = Alignment.CenterHorizontally
        ) {
            Text("Sistem Sortare Cutii", color = Color.White, fontSize = 26.sp)

            Spacer(modifier = Modifier.height(28.dp))

            CardBox {
                Text("Status", color = Color.Gray)

                Text(
                    text = if (connected) "Connected" else "Not connected",
                    color = if (connected) Color(0xFF00E676) else Color(0xFFFF5252),
                    fontSize = 22.sp
                )

                Spacer(modifier = Modifier.height(10.dp))

                Text(
                    text = "IP ESP32: $esp32Ip",
                    color = Color.LightGray,
                    fontSize = 14.sp
                )

                Spacer(modifier = Modifier.height(12.dp))

                Button(
                    onClick = {
                        ipInput = esp32Ip
                        showIpDialog = true
                    },
                    modifier = Modifier.fillMaxWidth(),
                    shape = RoundedCornerShape(14.dp)
                ) {
                    Text("Change IP")
                }
            }

            Spacer(modifier = Modifier.height(24.dp))

            ConfigButtonRow(
                text = "Configurare Culoare 1",
                enabled = buttonsEnabled && !started && configStep == 1 && !waitingForConfirmation,
                color = color1Box
            ) {
                sendMessageToEsp32(esp32Ip, 0x004)
                waitingForConfirmation = true
            }

            ConfigButtonRow(
                text = "Configurare Culoare 2",
                enabled = buttonsEnabled && !started && configStep == 2 && !waitingForConfirmation,
                color = color2Box
            ) {
                sendMessageToEsp32(esp32Ip, 0x008)
                waitingForConfirmation = true
            }

            ConfigButtonRow(
                text = "Configurare Culoare 3",
                enabled = buttonsEnabled && !started && configStep == 3 && !waitingForConfirmation,
                color = color3Box
            ) {
                sendMessageToEsp32(esp32Ip, 0x010)
                waitingForConfirmation = true
            }

            Row(
                modifier = Modifier.fillMaxWidth(),
                horizontalArrangement = Arrangement.spacedBy(12.dp)
            ) {
                AppButton(
                    text = "Start",
                    enabled = buttonsEnabled && allColorsConfigured && !started && !waitingForConfirmation,
                    modifier = Modifier.weight(1f)
                ) {
                    sendMessageToEsp32(esp32Ip, 0x020)
                    started = true
                }

                AppButton(
                    text = "Stop",
                    enabled = buttonsEnabled && allColorsConfigured && started,
                    modifier = Modifier.weight(1f)
                ) {
                    sendMessageToEsp32(esp32Ip, 0x002)
                    started = false
                }
            }

            Spacer(modifier = Modifier.height(12.dp))

            Text("Statistica sortare", color = Color.White, fontSize = 22.sp)

            Spacer(modifier = Modifier.height(12.dp))

            StatisticCard("Cutii culoarea 1", color1Count)
            StatisticCard("Cutii culoarea 2", color2Count)
            StatisticCard("Cutii culoarea 3", color3Count)
            StatisticCard("Culori nerecunoscute", unknownCount)
        }

        if (showIpDialog) {
            AlertDialog(
                onDismissRequest = { showIpDialog = false },
                containerColor = Color(0xFF1A1D29),
                shape = RoundedCornerShape(20.dp),
                title = {
                    Text(
                        text = "Schimba adresa IP ESP32",
                        color = Color.White
                    )
                },
                text = {
                    Column {
                        Text(
                            text = "Introdu noua adresa IP a ESP32:",
                            color = Color.LightGray
                        )

                        Spacer(modifier = Modifier.height(12.dp))

                        OutlinedTextField(
                            value = ipInput,
                            onValueChange = { ipInput = it },
                            singleLine = true,
                            label = {
                                Text("ESP32 IP")
                            },
                            placeholder = {
                                Text("192.168.137.50")
                            }
                        )
                    }
                },
                confirmButton = {
                    Button(
                        onClick = {
                            val newIp = ipInput.trim()

                            if (newIp.isNotEmpty()) {
                                esp32Ip = newIp

                                prefs.edit()
                                    .putString("esp32_ip", esp32Ip)
                                    .apply()

                                connected = false
                                buttonsEnabled = false
                                lastHeartbeatTime = 0L
                            }

                            showIpDialog = false
                        },
                        shape = RoundedCornerShape(14.dp)
                    ) {
                        Text("Save")
                    }
                },
                dismissButton = {
                    TextButton(
                        onClick = { showIpDialog = false }
                    ) {
                        Text("Cancel")
                    }
                }
            )
        }
    }
}

/*********************************************************************
 *    FUNCTION NAME: ConfigButtonRow
 *
 *    DESCRIPTION: Creates a button used for color configuration.
 *                 The function also displays a colored box representing
 *                 the configured color.
 **********************************************************************/
@Composable
fun ConfigButtonRow(text: String, enabled: Boolean, color: Color, onClick: () -> Unit) {
    Row(
        modifier = Modifier
            .fillMaxWidth()
            .padding(vertical = 5.dp),
        verticalAlignment = Alignment.CenterVertically
    ) {
        Button(
            enabled = enabled,
            onClick = onClick,
            modifier = Modifier
                .weight(1f)
                .padding(end = 12.dp),
            shape = RoundedCornerShape(14.dp)
        ) {
            Text(text)
        }

        Box(
            modifier = Modifier
                .size(34.dp)
                .background(color, RoundedCornerShape(8.dp))
                .border(1.dp, Color.White.copy(alpha = 0.4f), RoundedCornerShape(8.dp))
        )
    }
}

/*********************************************************************
 *    FUNCTION NAME: CardBox
 *
 *    DESCRIPTION: Creates a reusable card container used for grouping
 *                 interface elements.
 **********************************************************************/
@Composable
fun CardBox(content: @Composable ColumnScope.() -> Unit) {
    Card(
        modifier = Modifier.fillMaxWidth(),
        shape = RoundedCornerShape(20.dp),
        colors = CardDefaults.cardColors(containerColor = Color(0xFF1A1D29))
    ) {
        Column(modifier = Modifier.padding(20.dp), content = content)
    }
}

/*********************************************************************
 *    FUNCTION NAME: AppButton
 *
 *    DESCRIPTION: Creates a reusable application button.
 **********************************************************************/
@Composable
fun AppButton(
    text: String,
    enabled: Boolean,
    modifier: Modifier = Modifier,
    onClick: () -> Unit
) {
    Button(
        enabled = enabled,
        onClick = onClick,
        modifier = modifier.padding(vertical = 5.dp),
        shape = RoundedCornerShape(14.dp)
    ) {
        Text(text)
    }
}

/*********************************************************************
 *    FUNCTION NAME: StatisticCard
 *
 *    DESCRIPTION: Displays one statistic value inside a styled card.
 **********************************************************************/
@Composable
fun StatisticCard(title: String, value: Int) {
    Card(
        modifier = Modifier
            .fillMaxWidth()
            .padding(vertical = 5.dp),
        shape = RoundedCornerShape(16.dp),
        colors = CardDefaults.cardColors(containerColor = Color(0xFF1A1D29))
    ) {
        Row(
            modifier = Modifier
                .fillMaxWidth()
                .padding(18.dp),
            horizontalArrangement = Arrangement.SpaceBetween
        ) {
            Text(title, color = Color.White)
            Text(value.toString(), color = Color(0xFF00E5FF), fontSize = 20.sp)
        }
    }
}

/*********************************************************************
 *    FUNCTION NAME: parseRgbColor
 *
 *    DESCRIPTION: Converts a string received from ESP32 in RGB format
 *                 into a Color object used by the application.
 **********************************************************************/
fun parseRgbColor(message: String): Color? {
    return try {
        val clean = message.trim()
            .removePrefix("(")
            .removeSuffix(")")

        val parts = clean.split(",")

        if (parts.size != 3) return null

        val r = parts[0].trim().toInt().coerceIn(0, 255)
        val g = parts[1].trim().toInt().coerceIn(0, 255)
        val b = parts[2].trim().toInt().coerceIn(0, 255)

        Color(r, g, b)
    } catch (e: Exception) {
        null
    }
}

/*********************************************************************
 *    FUNCTION NAME: parseHexMessage
 *
 *    DESCRIPTION: Converts a hexadecimal message received as string
 *                 into an integer value.
 **********************************************************************/
fun parseHexMessage(message: String): Int? {
    return try {
        message.trim()
            .removePrefix("0x")
            .removePrefix("0X")
            .toInt(16)
    } catch (e: Exception) {
        null
    }
}

/*********************************************************************
 *    FUNCTION NAME: readMessageFromEsp32
 *
 *    DESCRIPTION: Reads the message available on the /read endpoint
 *                 of the ESP32 web server.
 **********************************************************************/
suspend fun readMessageFromEsp32(ip: String): String? {
    return readStringFromEndpoint(ip, "read")
}

/*********************************************************************
 *    FUNCTION NAME: readHeartbeatFromEsp32
 *
 *    DESCRIPTION: Reads and converts the heartbeat message from the
 *                 /heartbeat endpoint of the ESP32 web server.
 **********************************************************************/
suspend fun readHeartbeatFromEsp32(ip: String): Int? {
    val response = readStringFromEndpoint(ip, "heartbeat")
    return response?.let { parseHexMessage(it) }
}

/*********************************************************************
 *    FUNCTION NAME: readStringFromEndpoint
 *
 *    DESCRIPTION: Sends a GET request to a selected ESP32 endpoint
 *                 and returns the received text response.
 **********************************************************************/
suspend fun readStringFromEndpoint(ip: String, endpoint: String): String? {
    return withContext(Dispatchers.IO) {
        try {
            val url = URL("http://$ip/$endpoint")
            val connection = url.openConnection() as HttpURLConnection

            connection.requestMethod = "GET"
            connection.connectTimeout = 3000
            connection.readTimeout = 3000

            val response = connection.inputStream.bufferedReader().readText().trim()
            connection.disconnect()

            if (response.isEmpty()) null else response

        } catch (e: Exception) {
            null
        }
    }
}

/*********************************************************************
 *    FUNCTION NAME: sendMessageToEsp32
 *
 *    DESCRIPTION: Sends a hexadecimal command to ESP32 using the /send
 *                 endpoint of the web server.
 **********************************************************************/
fun sendMessageToEsp32(ip: String, message: Int) {
    Thread {
        try {
            val hexMessage = "0x" + message.toString(16).uppercase()
            val url = URL("http://$ip/send?msg=$hexMessage")

            val connection = url.openConnection() as HttpURLConnection
            connection.requestMethod = "GET"
            connection.connectTimeout = 3000
            connection.readTimeout = 3000

            val response = connection.inputStream.bufferedReader().readText()
            println("Raspuns ESP32: $response")

            connection.disconnect()
        } catch (e: Exception) {
            e.printStackTrace()
        }
    }.start()
}