#import <Foundation/Foundation.h>
#import <IOBluetooth/IOBluetooth.h>
int main(int c,char**v){ @autoreleasepool {
  IOBluetoothDevice *d=[IOBluetoothDevice deviceWithAddressString:[NSString stringWithUTF8String:v[1]]];
  IOReturn r=[d openConnection]; printf("open=0x%x connected=%d\n",r,[d isConnected]); fflush(stdout);
  [[NSRunLoop mainRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:8]];
  printf("after8s connected=%d\n",[d isConnected]); } return 0; }
