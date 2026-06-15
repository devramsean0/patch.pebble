import { setPatchHost, setOauthClientID } from "./config";

var Clay = require('@rebble/clay');
var clayConfig = require('./config.json');

export const clay = new Clay(clayConfig);

// @ts-expect-error - This event exists, it's just not recognised by pkts
Pebble.addEventListener("webviewclosed", async (e: any) => {
    console.log("Webview closed");

    if (!e.response) {
        console.log("Webview doesn't exist somehow idk")
        return
    }

    const settings = clay.getSettings(e.response, false);

    const patch_host = settings.patch_host.value;
    if (patch_host) {
        console.log("Patch Host:", patch_host)
        setPatchHost(patch_host);
    }

    const oauth_client_id = settings.oauth_client_id.value;
    if (oauth_client_id) {
        console.log("Oauth CLient ID:", oauth_client_id)
        setOauthClientID(oauth_client_id);
    }

})