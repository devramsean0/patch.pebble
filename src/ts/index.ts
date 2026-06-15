import "./config/setup.ts";
import { check_ready, get_user_code, poll_for_auth } from "./libs/auth.js";

Pebble.addEventListener("ready", async (e) => console.log("Hello from TS!"))

Pebble.addEventListener("appmessage", async (e) => {
    switch (e.payload["REQUEST"]) {
        case "AUTH":
            if (check_ready()) {
                const user_code = await get_user_code();
                await PebbleTS.sendAppMessage({ AUTH_COMPLETE_URL: user_code.verification_uri_complete})
/*                 const auth = await poll_for_auth(user_code.device_code, user_code.interval);

                if (typeof auth != "undefined") {

                } */
            }
    }
})