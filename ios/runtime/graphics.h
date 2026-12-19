#import <Foundation/Foundation.h>

// Sekiro writes UTF-16LE without a BOM. Change only the existing graphics fields.
static NSData *performanceConfig(NSData *data) {
    NSMutableString *xml = [[NSMutableString alloc] initWithData:data encoding:NSUTF16LittleEndianStringEncoding];
    if (![xml containsString:@"</config>"]) return nil;
    NSDictionary *options = @{
        @"Resolution-FullScreenWidth": @"1280", @"Resolution-FullScreenHeight": @"720",
        @"Resolution-WindowScreenWidth": @"1280", @"Resolution-WindowScreenHeight": @"720",
        @"Auto-detectBestRenderingSettings": @"OFF", @"QualitySetting": @"LOW",
        @"TextureQuality": @"LOW", @"Antialiasing": @"OFF", @"SSAO": @"OFF",
        @"DepthOfField": @"OFF", @"MotionBlur": @"OFF", @"ShadowQuality": @"LOW",
        @"LightingQuality": @"LOW", @"EffectsQuality": @"LOW", @"ReflectionQuality": @"LOW",
        @"WaterSurfaceQuality": @"LOW", @"ShadeQuality": @"LOW", @"LodQuality": @"LOW",
        @"VolumetricEffectQuality": @"LOW"
    };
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

static void applyGraphicsChoice(NSString *home, NSUserDefaults *prefs) {
    BOOL fast = ![prefs boolForKey:@"useOriginalGraphics"];
    NSString *key = @"activeVideoPreset";
    NSString *choice = fast ? @"720p" : @"original";
    // Only change settings on a preset transition. In-game edits then persist.
    if ([[prefs stringForKey:key] isEqual:choice]) return;
    NSString *path = [home stringByAppendingPathComponent:@"Library/Application Support/sekiro-recomp/c/users/Player/AppData/Roaming/Sekiro/GraphicsConfig.xml"];
    NSData *current = [NSData dataWithContentsOfFile:path];
    if (!current.length) return;
    NSString *backup = [home stringByAppendingPathComponent:@"Library/Application Support/SekiroOriginalGraphics.xml"];
    NSData *next = fast ? performanceConfig(current) : [NSData dataWithContentsOfFile:backup];
    if (!next.length) return;
    if (fast && ![NSFileManager.defaultManager fileExistsAtPath:backup] &&
        ![current writeToFile:backup options:NSDataWritingWithoutOverwriting error:nil]) return;
    if ([next writeToFile:path atomically:YES]) [prefs setObject:choice forKey:key];
}
