#import <Foundation/Foundation.h>
#import <IOBluetooth/IOBluetooth.h>
@interface D : NSObject <IOBluetoothDeviceInquiryDelegate> @end
@implementation D
- (void)deviceInquiryDeviceFound:(IOBluetoothDeviceInquiry*)s device:(IOBluetoothDevice*)d {
  printf("found %s  %s  class=0x%x rssi=%d\n", [[d addressString] UTF8String], [[d name] ?: @"?" UTF8String], [d classOfDevice], [d rawRSSI]); fflush(stdout); }
- (void)deviceInquiryComplete:(IOBluetoothDeviceInquiry*)s error:(IOReturn)e aborted:(BOOL)a { printf("done err=0x%x\n", e); exit(0); }
@end
int main(){ @autoreleasepool {
  D *d=[D new]; IOBluetoothDeviceInquiry *q=[IOBluetoothDeviceInquiry inquiryWithDelegate:d];
  [q setInquiryLength:20]; [q setUpdateNewDeviceNames:YES];
  IOReturn r=[q start]; printf("start=0x%x\n", r); fflush(stdout);
  for (IOBluetoothDevice *p in [IOBluetoothDevice pairedDevices]) printf("paired %s %s\n",[[p addressString] UTF8String],[[p name]?:@"?" UTF8String]);
  [[NSRunLoop mainRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:30]]; } return 0; }
