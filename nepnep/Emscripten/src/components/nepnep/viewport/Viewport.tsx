import COLORS from '@/types/colors'
import NepnepCanvas from './NepnepCanvas'
import ToolsBar from './ToolsBar'

export default function Viewport() {
    
    return (
        <div className={`relative flex items-center justify-center w-full h-full p-[4px] ${COLORS.bg_gray}`}>
            <div className='absolute w-full h-full flex p-[4px]'>
                <NepnepCanvas></NepnepCanvas>
            </div>
            <div className='absolute w-full h-full flex p-[8px] pointer-events-none'>
                <ToolsBar></ToolsBar>
            </div>
        </div>
    )
}