#import <Foundation/Foundation.h>

// Sekiro writes UTF-16LE without a BOM. Change only the existing graphics fields.
static NSData *performanceConfig(NSData *data, NSDictionary *options) {
    NSMutableString *xml = [[NSMutableString alloc] initWithData:data encoding:NSUTF16LittleEndianStringEncoding];
    if (![xml containsString:@"</config>"]) return nil;
    for (NSString *key in options) {
        NSRange open = [xml rangeOfString:[NSString stringWithFormat:@"<%@>", key]];
        NSRange close = [xml rangeOfString:[NSString stringWithFormat:@"</%@>", key]];
        if (open.location == NSNotFound || close.location == NSNotFound || close.location < NSMaxRange(open)) return nil;
        NSRange value = NSMakeRange(NSMaxRange(open), close.location - NSMaxRange(open));
        if ([[xml substringWithRange:value] containsString:@"<"]) return nil;
        [xml replaceCharactersInRange:value withString:options[key]];
    }
    return [xml dataUsingEncoding:NSUTF16LittleEndianStringEncoding];
}

static NSDictionary *presetOptions(NSString *preset) {
    if ([preset isEqualToString:@"1440p"]) return @{
        @"Resolution-FullScreenWidth": @"2560", @"Resolution-FullScreenHeight": @"1440",
        @"Resolution-WindowScreenWidth": @"2560", @"Resolution-WindowScreenHeight": @"1440",
        @"Auto-detectBestRenderingSettings": @"OFF", @"QualitySetting": @"MEDIUM",
        @"TextureQuality": @"MEDIUM", @"Antialiasing": @"OFF", @"SSAO": @"MEDIUM",
        @"DepthOfField": @"MEDIUM", @"MotionBlur": @"MEDIUM", @"ShadowQuality": @"MEDIUM",
        @"LightingQuality": @"MEDIUM", @"EffectsQuality": @"MEDIUM", @"ReflectionQuality": @"MEDIUM",
        @"WaterSurfaceQuality": @"MEDIUM", @"ShadeQuality": @"MEDIUM", @"LodQuality": @"MEDIUM",
        @"VolumetricEffectQuality": @"MEDIUM"
    };
    return @{
        @"Resolution-FullScreenWidth": @"1280", @"Resolution-FullScreenHeight": @"720",
        @"Resolution-WindowScreenWidth": @"1280", @"Resolution-WindowScreenHeight": @"720",
        @"Auto-detectBestRenderingSettings": @"OFF", @"QualitySetting": @"LOW",
        @"TextureQuality": @"LOW", @"Antialiasing": @"OFF", @"SSAO": @"OFF",
        @"DepthOfField": @"OFF", @"MotionBlur": @"OFF", @"ShadowQuality": @"LOW",
        @"LightingQuality": @"LOW", @"EffectsQuality": @"LOW", @"ReflectionQuality": @"LOW",
        @"WaterSurfaceQuality": @"LOW", @"ShadeQuality": @"LOW", @"LodQuality": @"LOW",
        @"VolumetricEffectQuality": @"LOW"
    };
}

// The graphics preset (Display settings): "720p" (low, the default), "1440p" (medium) or "original" (the game's own
// settings, restored from the backup kept before the first preset change). Older "useOriginalGraphics" still works.
static void applyGraphicsChoice(NSString *home, NSUserDefaults *prefs) {
    NSString *choice = [prefs stringForKey:@"graphicsPreset"];
    if (!choice) choice = [prefs boolForKey:@"useOriginalGraphics"] ? @"original" : @"720p";
    NSString *key = @"activeVideoPreset";
    // Only change settings on a preset transition. In-game edits then persist.
    if ([[prefs stringForKey:key] isEqual:choice]) return;
    NSString *path = [home stringByAppendingPathComponent:@"Library/Application Support/sekiro-recomp/c/users/Player/AppData/Roaming/Sekiro/GraphicsConfig.xml"];
    NSData *current = [NSData dataWithContentsOfFile:path];
    if (!current.length) return;
    NSString *backup = [home stringByAppendingPathComponent:@"Library/Application Support/SekiroOriginalGraphics.xml"];
    BOOL original = [choice isEqualToString:@"original"];
    NSData *next = original ? [NSData dataWithContentsOfFile:backup] : performanceConfig(current, presetOptions(choice));
    if (!next.length) return;
    if (!original && ![NSFileManager.defaultManager fileExistsAtPath:backup] &&
        ![current writeToFile:backup options:NSDataWritingWithoutOverwriting error:nil]) return;
    if ([next writeToFile:path atomically:YES]) [prefs setObject:choice forKey:key];
}
