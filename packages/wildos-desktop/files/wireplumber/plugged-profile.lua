-- Wild OS: the sound setup a laptop starts on, judged by its own outputs.
--
-- Many laptop sound chips keep the speakers and the headphone socket in
-- separate profiles ("HiFi (HDMI1, HDMI2, HDMI3, Headphones, ...)" and
-- "HiFi (HDMI1, HDMI2, HDMI3, ..., Speaker)"), and the headphones one ranks
-- higher. With nothing in the socket that profile is marked unavailable and
-- the speakers one wins. But once a monitor is plugged in over HDMI, its
-- HDMI outputs make the headphones profile count as available too, so it
-- takes over and the laptop's speakers drop out of the sound list (#124).
--
-- This runs just before WirePlumber's own choice (device/find-best-profile)
-- and, on a card like that, picks the highest ranked profile whose own
-- outputs (anything but HDMI and DisplayPort) are actually there: the
-- speakers with the socket empty, the headphones once they are plugged in.
-- A profile the person chose themselves (device/find-stored-profile) or one
-- a rule prefers is left as it is.

cutils = require ("common-utils")
log = Log.open_topic ("s-device")

local function external (route)
  local name = string.lower ((route.name or "") .. " " .. (route.description or ""))
  return name:find ("hdmi", 1, true) or name:find ("displayport", 1, true)
end

SimpleEventHook {
  name = "wildos/find-plugged-profile",
  after = { "device/find-stored-profile", "device/find-preferred-profile" },
  before = "device/find-best-profile",
  interests = {
    EventInterest {
      Constraint { "event.type", "=", "select-profile" },
    },
  },
  execute = function (event)
    if event:get_data ("selected-profile") then
      return
    end
    local device = event:get_subject ()
    if device.properties ["device.api"] ~= "alsa" then
      return
    end

    local profiles = {}
    for p in device:iterate_params ("EnumProfile") do
      local profile = cutils.parseParam (p, "EnumProfile")
      if profile and profile.name ~= "off" and profile.name ~= "pro-audio" then
        profiles [profile.index] = profile
      end
    end

    -- For each profile: whether it has outputs of its own, and whether any
    -- of them is there now.
    local own = {}
    local present = {}
    for p in device:iterate_params ("EnumRoute") do
      local route = cutils.parseParam (p, "EnumRoute")
      if route and route.direction == "Output" and route.profiles and not external (route) then
        for _, index in ipairs (route.profiles) do
          own [index] = true
          if route.available ~= "no" then
            present [index] = true
          end
        end
      end
    end

    -- Only a card where some profile's own output is unplugged needs this;
    -- every other card is left to WirePlumber.
    local split = false
    for index in pairs (own) do
      if profiles [index] and not present [index] then
        split = true
      end
    end
    if not split then
      return
    end

    local best = nil
    for index, profile in pairs (profiles) do
      if present [index] and profile.available ~= "no"
          and (best == nil or profile.priority > best.priority) then
        best = profile
      end
    end
    if best then
      log:info (device, string.format ("Wild OS: profile '%s', whose own outputs are there", best.name))
      event:set_data ("selected-profile", best)
    end
  end
}:register ()
