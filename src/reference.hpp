#pragma once

struct ReferenceImage {
 int width=0,height=0;
 vector<U> pixels;
};

inline bool readReferenceBmp(const string &path,ReferenceImage &result){
 ifstream in(path,ios::binary|ios::ate);
 if(!in)return false;
 auto length=in.tellg();
 if(length<54||length>static_cast<streamoff>(68*1024*1024))return false;
 vector<unsigned char> data(static_cast<size_t>(length));
 in.seekg(0);in.read(reinterpret_cast<char*>(data.data()),data.size());
 if(!in||data[0]!='B'||data[1]!='M')return false;
 auto word=[&](size_t p){return unsigned(data[p])|(unsigned(data[p+1])<<8);};
 auto dword=[&](size_t p){return uint32_t(word(p))|(uint32_t(word(p+2))<<16);};
 uint32_t offset=dword(10),header=dword(14),rawWidth=dword(18),rawHeight=dword(22);
 if(header<40||uint64_t(header)+14>data.size()||offset<uint64_t(header)+14||
    rawWidth==0||rawWidth>4096||rawHeight==0||word(26)!=1||dword(30)!=0)return false;
 int64_t signedHeight=rawHeight&0x80000000u?int64_t(rawHeight)-0x100000000LL:rawHeight;
 int64_t height=signedHeight<0?-signedHeight:signedHeight;
 unsigned bits=word(28);
 if(height>4096||(bits!=24&&bits!=32))return false;
 size_t stride=((size_t(rawWidth)*bits+31)/32)*4;
 if(offset>data.size()||stride*height>data.size()-offset)return false;
 ReferenceImage image;
 image.width=int(rawWidth);image.height=int(height);
 image.pixels.resize(size_t(image.width)*image.height);
 for(int y=0;y<image.height;y++){
  int sourceRow=signedHeight>0?image.height-1-y:y;
  size_t row=offset+size_t(sourceRow)*stride;
  for(int x=0;x<image.width;x++){
   size_t p=row+size_t(x)*(bits/8);
   image.pixels[size_t(y)*image.width+x]=(U(data[p+2])<<16)|(U(data[p+1])<<8)|data[p];
  }
 }
 result=move(image);return true;
}
