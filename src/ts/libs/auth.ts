import { getPatchHost, getOauthClientID } from "../config/config";

export function check_ready() {
    if (getPatchHost() && getOauthClientID()) {
        return true;
    } else return false;
}

export async function get_user_code(): Promise<UserCodeResponse> {
    const res = await fetch(`${getPatchHost()}/oauth/authorize_device`, {
        headers: {
            "Content-Type": "application/x-www-form-urlencoded"
        },
        body: `client_id=${getOauthClientID}&scope=read`
    })

    let data: RawUserCodeResponse = await res.json();

    return {
        verification_uri_complete: data.verification_uri_complete,
        interval: data.interval,
        expires_in: data.expires_in,
        device_code: data.device_code
    }
}

export async function poll_for_auth(device_code: string, interval: number): Promise<DevicePollResponse | undefined>{
    let success = false;
    try {
        const res = await fetch(`${getPatchHost()}/oauth/token`, {
            headers: {
                "Content-Type": "application/x-www-form-urlencoded"
            },
            body: `client_id=${getOauthClientID}&device_code=${device_code}&grant_type=urn:ietf:params:oauth:grant-type:device_code`
        })
        let data: RawDevicePollResponse= await res.json();

        success = true;
        return {
            access_token: data.access_token,
            refresh_token: data.refresh_token,
            expires_in: data.expires_in
        }
    } catch (err) {
        console.log(`Polling Error: ${err}`)
    } finally {
        if (!success) {
            setTimeout(() => poll_for_auth(device_code, interval), interval * 60)
        }
    }
}

interface UserCodeResponse {
    verification_uri_complete: String,
    interval: number,
    expires_in: number,
    device_code: string
}

interface RawUserCodeResponse {
    device_code: string,
    user_code: string,
    verification_uri: string,
    verification_uri_complete: string,
    expires_in: number,
    interval: number
}

interface DevicePollResponse {
    access_token: string,
    refresh_token: string,
    expires_in: number
}

interface RawDevicePollResponse {
    access_token: string,
    token_type: string,
    expires_in: number,
    refresh_token: string,
    scope: string
}