
enum ConfigKeys {
    PatchHost = "patch_host",
    OauthClientID = "oauth_client_id"
}

export function getPatchHost(): string | null {
    return localStorage.getItem(ConfigKeys.PatchHost);
}

export function setPatchHost(token: string) {
    localStorage.setItem(ConfigKeys.PatchHost, token);
}

export function getOauthClientID(): string | null {
    return localStorage.getItem(ConfigKeys.PatchHost);
}

export function setOauthClientID(token: string) {
    localStorage.setItem(ConfigKeys.PatchHost, token);
}

export function clearAllConfig() {
    for (const key in ConfigKeys) {
        localStorage.removeItem(key);
    }
}